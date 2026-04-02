#include "executor.h"
#include "builtins.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int g_last_status = 0;

/* =========================================================
 * I/O redirection helpers
 * ========================================================= */

/**
 * Open the files specified in cmd and dup them onto stdin/stdout.
 *
 * If saved_in / saved_out are non-NULL the original fds are dup-ed
 * into them first (so the caller can restore them afterwards).
 * Pass NULL when calling from a forked child (no need to restore).
 *
 * Returns 0 on success, -1 on error.
 */
static int apply_redirections(const cmd_t *cmd, int *saved_in, int *saved_out)
{
    if (saved_in)  *saved_in  = -1;
    if (saved_out) *saved_out = -1;

    if (cmd->input_file) {
        if (saved_in) *saved_in = dup(STDIN_FILENO);
        int fd = open(cmd->input_file, O_RDONLY);
        if (fd < 0) { perror(cmd->input_file); return -1; }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    if (cmd->output_file) {
        if (saved_out) *saved_out = dup(STDOUT_FILENO);
        int flags = O_WRONLY | O_CREAT |
                    (cmd->append ? O_APPEND : O_TRUNC);
        int fd = open(cmd->output_file, flags, 0644);
        if (fd < 0) { perror(cmd->output_file); return -1; }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }

    return 0;
}

/** Restore previously saved stdin/stdout fds. */
static void restore_fds(int saved_in, int saved_out)
{
    if (saved_in  >= 0) { dup2(saved_in,  STDIN_FILENO);  close(saved_in);  }
    if (saved_out >= 0) { dup2(saved_out, STDOUT_FILENO); close(saved_out); }
}

/* =========================================================
 * Execute a single command  (no inter-process pipe)
 * ========================================================= */

static int exec_single(cmd_t *cmd, int background)
{
    /*
     * Built-ins run in the parent process so that state-changing
     * commands (cd, exit, history) actually affect the shell.
     * We save & restore the std fds so that  "echo hi > file"  works
     * without permanently redirecting the shell's own stdout.
     */
    if (is_builtin(cmd->argv[0]) && !background) {
        int si = -1, so = -1;
        if (apply_redirections(cmd, &si, &so) < 0) return 1;
        int ret = run_builtin(cmd);
        restore_fds(si, so);
        return ret;
    }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {                          /* ---- child ---- */
        /* Restore default signal disposition */
        signal(SIGINT,  SIG_DFL);
        signal(SIGQUIT, SIG_DFL);

        if (apply_redirections(cmd, NULL, NULL) < 0) _exit(1);

        if (is_builtin(cmd->argv[0]))
            _exit(run_builtin(cmd));

        execvp(cmd->argv[0], cmd->argv);
        fprintf(stderr, "minish: %s: %s\n", cmd->argv[0], strerror(errno));
        _exit(127);
    }

    /* ---- parent ---- */
    if (background) {
        printf("[bg] pid %d started\n", pid);
        return 0;
    }

    int st;
    waitpid(pid, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 1;
}

/* =========================================================
 * Execute a multi-stage pipeline
 *
 *   cmd[0]  | cmd[1]  | ... | cmd[n-1]
 *
 * For n stages we need n-1 pipes.
 * We track prev_fd (read-end of the last pipe) as we iterate.
 * ========================================================= */

static int exec_pipeline(pipeline_t *pl)
{
    int    n    = pl->cmd_count;
    pid_t *pids = malloc(n * sizeof(pid_t));
    if (!pids) { perror("malloc"); return 1; }

    int    prev_fd = -1;   /* read-end of previous pipe stage */
    cmd_t *cmd     = pl->first;

    for (int i = 0; i < n; i++, cmd = cmd->next) {
        int  pipefd[2] = { -1, -1 };
        int  is_last   = (i == n - 1);

        /* Create the pipe that connects this stage to the next */
        if (!is_last) {
            if (pipe(pipefd) < 0) {
                perror("pipe");
                free(pids);
                return 1;
            }
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            if (!is_last) { close(pipefd[0]); close(pipefd[1]); }
            free(pids);
            return 1;
        }

        if (pid == 0) {                      /* ---- child ---- */
            signal(SIGINT,  SIG_DFL);
            signal(SIGQUIT, SIG_DFL);

            /* Wire up stdin from the previous stage */
            if (prev_fd != -1) {
                dup2(prev_fd, STDIN_FILENO);
                close(prev_fd);
            }

            /* Wire up stdout to the next stage */
            if (!is_last) {
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[0]);
                close(pipefd[1]);
            }

            /*
             * File redirections override the pipe if both are given
             * (e.g.  "cat < input.txt | grep foo"  is valid).
             */
            if (apply_redirections(cmd, NULL, NULL) < 0) _exit(1);

            if (is_builtin(cmd->argv[0]))
                _exit(run_builtin(cmd));

            execvp(cmd->argv[0], cmd->argv);
            fprintf(stderr, "minish: %s: %s\n", cmd->argv[0], strerror(errno));
            _exit(127);
        }

        /* ---- parent bookkeeping ---- */
        pids[i] = pid;

        /* Close the read-end we passed to the previous child */
        if (prev_fd != -1) close(prev_fd);

        if (!is_last) {
            /* Close write-end (child has its own copy) */
            close(pipefd[1]);
            /* Keep read-end to hand to the next child */
            prev_fd = pipefd[0];
        }
    }

    if (prev_fd != -1) close(prev_fd);  /* final cleanup */

    /* ---- wait for all children ---- */
    int last_status = 0;

    if (!pl->background) {
        for (int i = 0; i < n; i++) {
            int st;
            waitpid(pids[i], &st, 0);
            if (i == n - 1)
                last_status = WIFEXITED(st) ? WEXITSTATUS(st) : 1;
        }
    } else {
        printf("[bg] pipeline started (last pid %d)\n", pids[n - 1]);
    }

    free(pids);
    return last_status;
}

/* =========================================================
 * Public entry point
 * ========================================================= */

int execute(pipeline_t *pl)
{
    if (!pl || !pl->first || pl->first->argc == 0) return 0;

    int status = (pl->cmd_count == 1)
                 ? exec_single(pl->first, pl->background)
                 : exec_pipeline(pl);

    g_last_status = status;
    return status;
}
