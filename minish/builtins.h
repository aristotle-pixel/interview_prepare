#ifndef BUILTINS_H
#define BUILTINS_H

#include "parser.h"

/* -------------------------------------------------------
 * Built-in commands executed directly in the shell process.
 *
 * Supported:
 *   cd [dir]        Change directory (defaults to $HOME)
 *   pwd             Print working directory
 *   echo [args...]  Print arguments
 *   history         List command history
 *   help            Show usage summary
 *   exit [code]     Exit the shell
 * ------------------------------------------------------- */

/** Returns 1 if name is a built-in command, 0 otherwise. */
int is_builtin(const char *name);

/** Execute a built-in. Returns its exit status (0 = success). */
int run_builtin(const cmd_t *cmd);

#endif /* BUILTINS_H */
