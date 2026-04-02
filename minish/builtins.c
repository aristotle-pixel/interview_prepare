#include "builtins.h"
#include "history.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* =========================================================
 * Individual builtin implementations
 * ========================================================= */

static int builtin_cd(const cmd_t *cmd)
{
    const char *dir = (cmd->argc > 1) ? cmd->argv[1] : getenv("HOME");
    if (!dir) {
        fprintf(stderr, "cd: HOME not set\n");
        return 1;
    }
    if (chdir(dir) != 0) {
        perror("cd");
        return 1;
    }
    return 0;
}

static int builtin_pwd(const cmd_t *cmd)
{
    (void)cmd;
    char buf[4096];
    if (!getcwd(buf, sizeof(buf))) {
        perror("pwd");
        return 1;
    }
    printf("%s\n", buf);
    return 0;
}

static int builtin_echo(const cmd_t *cmd)
{
    /* Support -n flag: suppress trailing newline */
    int start = 1;
    int newline = 1;
    if (cmd->argc > 1 && strcmp(cmd->argv[1], "-n") == 0) {
        newline = 0;
        start   = 2;
    }
    for (int i = start; i < cmd->argc; i++) {
        if (i > start) putchar(' ');
        fputs(cmd->argv[i], stdout);
    }
    if (newline) putchar('\n');
    return 0;
}

static int builtin_history(const cmd_t *cmd)
{
    (void)cmd;
    history_print();
    return 0;
}

static int builtin_help(const cmd_t *cmd)
{
    (void)cmd;
    printf("\033[1;32mminish\033[0m – a minimal shell for interview practice\n\n");
    printf("\033[1mBuilt-in commands:\033[0m\n");
    printf("  %-20s %s\n", "cd [dir]",      "Change directory (default: $HOME)");
    printf("  %-20s %s\n", "pwd",           "Print working directory");
    printf("  %-20s %s\n", "echo [-n] ...", "Print arguments");
    printf("  %-20s %s\n", "history",       "Show command history");
    printf("  %-20s %s\n", "help",          "Show this help");
    printf("  %-20s %s\n", "exit [code]",   "Exit the shell");
    printf("\n\033[1mSpecial syntax:\033[0m\n");
    printf("  %-20s %s\n", "cmd1 | cmd2",   "Pipe stdout of cmd1 to stdin of cmd2");
    printf("  %-20s %s\n", "cmd > file",    "Redirect stdout to file (overwrite)");
    printf("  %-20s %s\n", "cmd >> file",   "Redirect stdout to file (append)");
    printf("  %-20s %s\n", "cmd < file",    "Redirect stdin from file");
    printf("  %-20s %s\n", "cmd &",         "Run in background");
    printf("  %-20s %s\n", "# comment",     "Everything after # is ignored");
    printf("\n");
    return 0;
}

static int builtin_exit(const cmd_t *cmd)
{
    int code = (cmd->argc > 1) ? atoi(cmd->argv[1]) : 0;
    history_free();
    exit(code);
}

/* =========================================================
 * Dispatch table
 * ========================================================= */

static const struct {
    const char *name;
    int (*fn)(const cmd_t *);
} g_builtins[] = {
    { "cd",      builtin_cd      },
    { "pwd",     builtin_pwd     },
    { "echo",    builtin_echo    },
    { "history", builtin_history },
    { "help",    builtin_help    },
    { "exit",    builtin_exit    },
    { NULL,      NULL            }
};

int is_builtin(const char *name)
{
    if (!name) return 0;
    for (int i = 0; g_builtins[i].name; i++)
        if (strcmp(g_builtins[i].name, name) == 0) return 1;
    return 0;
}

int run_builtin(const cmd_t *cmd)
{
    if (!cmd || !cmd->argv[0]) return 1;
    for (int i = 0; g_builtins[i].name; i++)
        if (strcmp(g_builtins[i].name, cmd->argv[0]) == 0)
            return g_builtins[i].fn(cmd);
    return 127; /* should not reach here */
}
