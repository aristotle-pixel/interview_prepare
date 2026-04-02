#include "history.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *g_entries[HISTORY_MAX];
static int   g_count = 0;

void history_add(const char *line)
{
    if (!line || *line == '\0') return;

    if (g_count == HISTORY_MAX) {
        /* Ring: drop the oldest entry and shift left */
        free(g_entries[0]);
        memmove(g_entries, g_entries + 1,
                (HISTORY_MAX - 1) * sizeof(char *));
        g_count--;
    }
    g_entries[g_count++] = strdup(line);
}

void history_print(void)
{
    if (g_count == 0) {
        printf("  (no history)\n");
        return;
    }
    for (int i = 0; i < g_count; i++)
        printf("  %3d  %s\n", i + 1, g_entries[i]);
}

const char *history_get(int idx)
{
    if (idx < 1 || idx > g_count) return NULL;
    return g_entries[idx - 1];
}

int history_count(void) { return g_count; }

void history_free(void)
{
    for (int i = 0; i < g_count; i++) {
        free(g_entries[i]);
        g_entries[i] = NULL;
    }
    g_count = 0;
}
