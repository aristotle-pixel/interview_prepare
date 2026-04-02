#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

/* -------------------------------------------------------
 * Hash Table  (Separate Chaining, Dynamic Resizing)
 *
 * Key   : const char *  (null-terminated string)
 * Value : int
 * -------------------------------------------------------*/

#define HT_INITIAL_CAPACITY  8
#define HT_LOAD_FACTOR_HIGH  0.75   /* expand  when load > 0.75 */
#define HT_LOAD_FACTOR_LOW   0.25   /* shrink  when load < 0.25 */
#define HT_GROW_FACTOR       2
#define HT_SHRINK_FACTOR     2

/* ---------- internal node (linked-list bucket) --------- */
typedef struct ht_node {
    char          *key;
    int            value;
    struct ht_node *next;
} ht_node_t;

/* ---------- hash table handle --------------------------- */
typedef struct {
    ht_node_t **buckets;   /* array of bucket heads         */
    size_t      capacity;  /* number of buckets             */
    size_t      size;      /* number of key-value pairs     */
} hash_table_t;

/* ---------- public API ---------------------------------- */

/** Allocate and initialise a new hash table. */
hash_table_t *ht_create(void);

/** Free all memory owned by the hash table. */
void          ht_destroy(hash_table_t *ht);

/** Insert or update a key-value pair.
 *  Returns 1 on success, 0 on allocation failure. */
int           ht_insert(hash_table_t *ht, const char *key, int value);

/** Search for a key.
 *  Returns 1 and writes *value if found, returns 0 otherwise. */
int           ht_search(hash_table_t *ht, const char *key, int *value);

/** Delete a key.
 *  Returns 1 if the key existed and was removed, 0 otherwise. */
int           ht_delete(hash_table_t *ht, const char *key);

/** Current number of stored key-value pairs. */
size_t        ht_size(const hash_table_t *ht);

/** Print a diagnostic view of every bucket. */
void          ht_print(const hash_table_t *ht);

#endif /* HASH_TABLE_H */
