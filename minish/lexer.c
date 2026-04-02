#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------------------------------------------------------
 * Internal helpers
 * ------------------------------------------------------- */

static int tl_push(token_list_t *tl, token_type_t type, char *value)
{
    if (tl->count == tl->cap) {
        int new_cap = tl->cap * 2;
        token_t *tmp = realloc(tl->data, new_cap * sizeof(token_t));
        if (!tmp) return 0;
        tl->data = tmp;
        tl->cap  = new_cap;
    }
    tl->data[tl->count].type  = type;
    tl->data[tl->count].value = value;
    tl->count++;
    return 1;
}

/* -------------------------------------------------------
 * Public API
 * ------------------------------------------------------- */

token_list_t *lexer_tokenize(const char *line)
{
    if (!line) return NULL;

    token_list_t *tl = malloc(sizeof(token_list_t));
    if (!tl) return NULL;

    tl->cap   = 16;
    tl->count = 0;
    tl->data  = malloc(tl->cap * sizeof(token_t));
    if (!tl->data) { free(tl); return NULL; }

    const char *p = line;

    while (*p) {
        /* Skip whitespace */
        if (isspace((unsigned char)*p)) { p++; continue; }

        /* Comment – ignore rest of line */
        if (*p == '#') break;

        /* Pipe */
        if (*p == '|') {
            if (!tl_push(tl, TOKEN_PIPE, NULL)) goto oom;
            p++;
            continue;
        }

        /* Background */
        if (*p == '&') {
            if (!tl_push(tl, TOKEN_BACKGROUND, NULL)) goto oom;
            p++;
            continue;
        }

        /* Redirection: >> or > */
        if (*p == '>') {
            if (*(p + 1) == '>') {
                if (!tl_push(tl, TOKEN_REDIR_APPEND, NULL)) goto oom;
                p += 2;
            } else {
                if (!tl_push(tl, TOKEN_REDIR_OUT, NULL)) goto oom;
                p++;
            }
            continue;
        }

        /* Redirection: < */
        if (*p == '<') {
            if (!tl_push(tl, TOKEN_REDIR_IN, NULL)) goto oom;
            p++;
            continue;
        }

        /* Quoted string (single or double quotes) */
        if (*p == '"' || *p == '\'') {
            char quote = *p++;
            const char *start = p;
            while (*p && *p != quote) p++;

            int   len = (int)(p - start);
            char *val = malloc(len + 1);
            if (!val) goto oom;
            memcpy(val, start, len);
            val[len] = '\0';

            if (!tl_push(tl, TOKEN_WORD, val)) { free(val); goto oom; }
            if (*p == quote) p++;   /* skip closing quote */
            continue;
        }

        /* Unquoted word: read until whitespace or special char */
        {
            const char *start = p;
            while (*p &&
                   !isspace((unsigned char)*p) &&
                   *p != '|' && *p != '&' &&
                   *p != '<' && *p != '>' &&
                   *p != '"' && *p != '\'' && *p != '#')
                p++;

            int   len = (int)(p - start);
            char *val = malloc(len + 1);
            if (!val) goto oom;
            memcpy(val, start, len);
            val[len] = '\0';

            if (!tl_push(tl, TOKEN_WORD, val)) { free(val); goto oom; }
        }
    }

    tl_push(tl, TOKEN_EOF, NULL);
    return tl;

oom:
    fprintf(stderr, "lexer: out of memory\n");
    token_list_free(tl);
    return NULL;
}

void token_list_free(token_list_t *tl)
{
    if (!tl) return;
    for (int i = 0; i < tl->count; i++)
        free(tl->data[i].value);
    free(tl->data);
    free(tl);
}
