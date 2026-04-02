#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

/* -------------------------------------------------------
 * Parser – converts a token list into a pipeline of commands.
 *
 * Example:  ls -la | grep foo > out.txt &
 *
 *   pipeline_t
 *     ├── background = 1
 *     └── first ──► cmd_t { argv=["ls","-la"], next ──► }
 *                   cmd_t { argv=["grep","foo"],
 *                           output_file="out.txt", next=NULL }
 * ------------------------------------------------------- */

#define CMD_MAX_ARGS 63   /* argv has CMD_MAX_ARGS+1 slots (+ NULL) */

typedef struct cmd {
    char       *argv[CMD_MAX_ARGS + 1];  /* NULL-terminated                */
    int         argc;                    /* number of arguments            */
    char       *input_file;              /* filename after '<', or NULL    */
    char       *output_file;             /* filename after '>' / '>>'      */
    int         append;                  /* 1 if '>>', 0 if '>'            */
    struct cmd *next;                    /* next stage in pipeline         */
} cmd_t;

typedef struct {
    cmd_t *first;        /* head of the linked-list of stages    */
    int    cmd_count;    /* number of stages                     */
    int    background;   /* 1 if the whole pipeline runs in bg   */
} pipeline_t;

/** Parse token list into a pipeline. Returns NULL on error / empty input. */
pipeline_t *parser_parse(const token_list_t *tl);

/** Free a pipeline and all its commands. */
void        pipeline_free(pipeline_t *pl);

#endif /* PARSER_H */
