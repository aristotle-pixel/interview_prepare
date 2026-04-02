#include "lexer.h"
#include "parser.h"
#include "executor.h"
#include "history.h"
#include "builtins.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

#define LINE_BUF_SIZE 4096

/* =========================================================
 * Signal handlers
 * ========================================================= */

/**
 * SIGCHLD: reap zombie background processes automatically.
 * We use WNOHANG so we never block.
 */
static void sigchld_handler(int sig)
{
    (void)sig;
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        /* Optionally notify the user */
        char msg[64];
        int  n = snprintf(msg, sizeof(msg), "\n[bg] pid %d done\n", pid);
        write(STDOUT_FILENO, msg, n);
    }
}

/**
 * SIGINT (Ctrl-C): in the parent shell we just print a newline
 * so a half-typed command doesn't litter the terminal.
 * Children reset this to SIG_DFL before exec, so they die normally.
 */
static void sigint_handler(int sig)
{
    (void)sig;
    write(STDOUT_FILENO, "\n", 1);
}

/* =========================================================
 * Prompt
 * ========================================================= */

static void print_prompt(void)
{
    char cwd[4096];
    if (!getcwd(cwd, sizeof(cwd)))
        cwd[0] = '\0';

    /* Show only the last path component for brevity */
    const char *base = strrchr(cwd, '/');
    const char *dir  = (base && base[1]) ? base + 1
                     : (*cwd)            ? cwd
                                         : "/";

    /* Coloured prompt:  minish:dirname$  */
    printf("\033[1;32mminish\033[0m:\033[1;34m%s\033[0m$ ", dir);
    fflush(stdout);
}

/* =========================================================
 * Utility
 * ========================================================= */

static void strip_newline(char *s)
{
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

/* =========================================================
 * main – REPL
 * ========================================================= */

int main(void)
{
    /* ---- signal setup ---- */
    struct sigaction sa;

    /* SIGINT: custom handler in parent */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigint_handler;
    sa.sa_flags   = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);

    /* SIGQUIT (Ctrl-\): ignore in shell */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGQUIT, &sa, NULL);

    /* SIGCHLD: reap background children */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigchld_handler;
    sa.sa_flags   = SA_RESTART | SA_NOCLDSTOP;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGCHLD, &sa, NULL);

    /* ---- welcome banner ---- */
    printf("\033[1;32m");
    printf(" __  __  _         _  \n");
    printf("|  \\/  |(_)  _ __ (_) \n");
    printf("| |\\/| || | | '_ \\| |\n");
    printf("| |  | || | | | | | |\n");
    printf("|_|  |_||_| |_| |_|_|\n");
    printf("\033[0m");
    printf("  a minimal shell  –  type \033[1mhelp\033[0m to get started\n\n");

    char line[LINE_BUF_SIZE];

    while (1) {
        print_prompt();

        if (!fgets(line, sizeof(line), stdin)) {
            /* Ctrl-D / EOF */
            printf("\nexit\n");
            break;
        }

        strip_newline(line);

        /* Ignore blank lines and comments */
        const char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0' || *p == '#') continue;

        /* Record in history */
        history_add(line);

        /* ---- Lex ---- */
        token_list_t *tl = lexer_tokenize(line);
        if (!tl) continue;

        /* ---- Parse ---- */
        pipeline_t *pl = parser_parse(tl);
        token_list_free(tl);
        if (!pl) continue;

        /* ---- Execute ---- */
        execute(pl);
        pipeline_free(pl);
    }

    history_free();
    return g_last_status;
}
