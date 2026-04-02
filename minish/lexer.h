#ifndef LEXER_H
#define LEXER_H

/* -------------------------------------------------------
 * Lexer – splits a command line into a flat token list.
 *
 * Recognised tokens:
 *   WORD          – any unquoted or quoted string
 *   PIPE          – |
 *   REDIR_IN      – <
 *   REDIR_OUT     – >
 *   REDIR_APPEND  – >>
 *   BACKGROUND    – &
 *   EOF           – end of input
 * ------------------------------------------------------- */

typedef enum {
    TOKEN_WORD,
    TOKEN_PIPE,
    TOKEN_REDIR_IN,
    TOKEN_REDIR_OUT,
    TOKEN_REDIR_APPEND,
    TOKEN_BACKGROUND,
    TOKEN_EOF
} token_type_t;

typedef struct {
    token_type_t  type;
    char         *value;   /* heap-allocated; non-NULL only for TOKEN_WORD */
} token_t;

typedef struct {
    token_t *data;
    int      count;
    int      cap;
} token_list_t;

/** Tokenise a null-terminated line. Returns NULL on allocation failure. */
token_list_t *lexer_tokenize(const char *line);

/** Free all memory owned by the token list. */
void          token_list_free(token_list_t *tl);

#endif /* LEXER_H */
