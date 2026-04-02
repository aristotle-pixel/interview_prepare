#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------------------------------------------------------
 * Internal helpers
 * ------------------------------------------------------- */

static cmd_t *cmd_new(void)
{
    return calloc(1, sizeof(cmd_t));
}

/* Free a single cmd_t (and the strings it owns) */
static void cmd_free_one(cmd_t *c)
{
    if (!c) return;
    for (int i = 0; i < c->argc; i++) free(c->argv[i]);
    free(c->input_file);
    free(c->output_file);
    free(c);
}

void pipeline_free(pipeline_t *pl)
{
    if (!pl) return;
    cmd_t *c = pl->first;
    while (c) {
        cmd_t *next = c->next;
        cmd_free_one(c);
        c = next;
    }
    free(pl);
}

/* -------------------------------------------------------
 * Public API
 * ------------------------------------------------------- */

pipeline_t *parser_parse(const token_list_t *tl)
{
    if (!tl || tl->count == 0) return NULL;

    pipeline_t *pl = calloc(1, sizeof(pipeline_t));
    if (!pl) return NULL;

    cmd_t *head = cmd_new();
    if (!head) { free(pl); return NULL; }

    pl->first     = head;
    pl->cmd_count = 1;

    cmd_t *cur  = head;   /* command being built */
    cmd_t *tail = head;   /* last command in chain */

    for (int i = 0; i < tl->count; i++) {
        token_t *tok = &tl->data[i];

        switch (tok->type) {

        /* ---- plain argument ---- */
        case TOKEN_WORD:
            if (cur->argc >= CMD_MAX_ARGS) {
                fprintf(stderr, "minish: too many arguments\n");
                pipeline_free(pl);
                return NULL;
            }
            cur->argv[cur->argc++] = strdup(tok->value);
            break;

        /* ---- pipe: start next stage ---- */
        case TOKEN_PIPE: {
            cmd_t *next_cmd = cmd_new();
            if (!next_cmd) { pipeline_free(pl); return NULL; }
            tail->next = next_cmd;
            tail       = next_cmd;
            cur        = next_cmd;
            pl->cmd_count++;
            break;
        }

        /* ---- input redirection: < file ---- */
        case TOKEN_REDIR_IN:
            if (i + 1 < tl->count &&
                tl->data[i + 1].type == TOKEN_WORD) {
                free(cur->input_file);
                cur->input_file = strdup(tl->data[++i].value);
            } else {
                fprintf(stderr, "minish: expected filename after '<'\n");
                pipeline_free(pl);
                return NULL;
            }
            break;

        /* ---- output redirection: > file ---- */
        case TOKEN_REDIR_OUT:
            if (i + 1 < tl->count &&
                tl->data[i + 1].type == TOKEN_WORD) {
                free(cur->output_file);
                cur->output_file = strdup(tl->data[++i].value);
                cur->append = 0;
            } else {
                fprintf(stderr, "minish: expected filename after '>'\n");
                pipeline_free(pl);
                return NULL;
            }
            break;

        /* ---- append redirection: >> file ---- */
        case TOKEN_REDIR_APPEND:
            if (i + 1 < tl->count &&
                tl->data[i + 1].type == TOKEN_WORD) {
                free(cur->output_file);
                cur->output_file = strdup(tl->data[++i].value);
                cur->append = 1;
            } else {
                fprintf(stderr, "minish: expected filename after '>>'\n");
                pipeline_free(pl);
                return NULL;
            }
            break;

        /* ---- background flag ---- */
        case TOKEN_BACKGROUND:
            pl->background = 1;
            break;

        case TOKEN_EOF:
            goto done;
        }
    }

done:
    /* NULL-terminate argv for every stage */
    for (cmd_t *c = head; c; c = c->next)
        c->argv[c->argc] = NULL;

    /* Reject completely empty input */
    if (head->argc == 0 && !head->next) {
        pipeline_free(pl);
        return NULL;
    }
    return pl;
}
