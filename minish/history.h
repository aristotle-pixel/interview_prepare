#ifndef HISTORY_H
#define HISTORY_H

/* -------------------------------------------------------
 * Command history – ring buffer of the last HISTORY_MAX
 * commands entered by the user.
 * ------------------------------------------------------- */

#define HISTORY_MAX 100

/** Add a line to the history (ignores blank strings). */
void        history_add(const char *line);

/** Print all history entries to stdout. */
void        history_print(void);

/** Retrieve the entry at 1-based index; NULL if out of range. */
const char *history_get(int index);

/** Number of entries currently stored. */
int         history_count(void);

/** Free all stored strings (call before exit). */
void        history_free(void);

#endif /* HISTORY_H */
