#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

/* -------------------------------------------------------
 * Executor – runs a parsed pipeline.
 *
 * Handles:
 *   • Single external commands
 *   • Multi-stage pipelines  (cmd1 | cmd2 | cmd3)
 *   • File I/O redirection   (>, >>, <)
 *   • Background execution   (&)
 *   • Built-ins run in parent process with fd save/restore
 * ------------------------------------------------------- */

/** Exit status of the most recently executed command. */
extern int g_last_status;

/** Execute a pipeline. Returns exit status of the last stage. */
int execute(pipeline_t *pl);

#endif /* EXECUTOR_H */
