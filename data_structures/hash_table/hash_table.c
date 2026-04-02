#include "hash_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================
 * Internal helpers
 * ========================================================= */

/* djb2 hash – simple, fast, good distribution for strings */
static size_t hash_fn(const char *key, size_t capacity)
{
    unsigned long h = 5381;
    int c;
    while ((c = (unsigned char)*key++))
        h = ((h << 5) + h) ^ c;   /* h = h*33 XOR c */
    return h % capacity;
}

/* Allocate a new node; returns NULL on failure */
static ht_node_t *node_create(const char *key, int value)
{
    ht_node_t *n = malloc(sizeof(ht_node_t));
    if (!n) return NULL;

    n->key = strdup(key);
    if (!n->key) { free(n); return NULL; }

    n->value = value;
    n->next  = NULL;
    return n;
}

/* Free a single node (key + struct) */
static void node_free(ht_node_t *n)
{
    free(n->key);
    free(n);
}

/* =========================================================
 * Resize (rehash into a table of new_capacity buckets)
 * ========================================================= */
static int ht_resize(hash_table_t *ht, size_t new_capacity)
{
    /* Allocate new bucket array */
    ht_node_t **new_buckets = calloc(new_capacity, sizeof(ht_node_t *));
    if (!new_buckets) return 0;

    /* Rehash every existing node */
    for (size_t i = 0; i < ht->capacity; i++) {
        ht_node_t *cur = ht->buckets[i];
        while (cur) {
            ht_node_t *next = cur->next;

            size_t idx  = hash_fn(cur->key, new_capacity);
            cur->next   = new_buckets[idx];
            new_buckets[idx] = cur;

            cur = next;
        }
    }

    free(ht->buckets);
    ht->buckets  = new_buckets;
    ht->capacity = new_capacity;
    return 1;
}

/* =========================================================
 * Public API
 * ========================================================= */

hash_table_t *ht_create(void)
{
    hash_table_t *ht = malloc(sizeof(hash_table_t));
    if (!ht) return NULL;

    ht->buckets = calloc(HT_INITIAL_CAPACITY, sizeof(ht_node_t *));
    if (!ht->buckets) { free(ht); return NULL; }

    ht->capacity = HT_INITIAL_CAPACITY;
    ht->size     = 0;
    return ht;
}

void ht_destroy(hash_table_t *ht)
{
    if (!ht) return;

    for (size_t i = 0; i < ht->capacity; i++) {
        ht_node_t *cur = ht->buckets[i];
        while (cur) {
            ht_node_t *next = cur->next;
            node_free(cur);
            cur = next;
        }
    }
    free(ht->buckets);
    free(ht);
}

int ht_insert(hash_table_t *ht, const char *key, int value)
{
    if (!ht || !key) return 0;

    /* --- Check load factor BEFORE inserting --- */
    double load = (double)(ht->size + 1) / (double)ht->capacity;
    if (load > HT_LOAD_FACTOR_HIGH) {
        if (!ht_resize(ht, ht->capacity * HT_GROW_FACTOR)) return 0;
    }

    size_t idx = hash_fn(key, ht->capacity);

    /* Update value if key already exists */
    for (ht_node_t *n = ht->buckets[idx]; n; n = n->next) {
        if (strcmp(n->key, key) == 0) {
            n->value = value;
            return 1;
        }
    }

    /* Insert new node at head of bucket */
    ht_node_t *new_node = node_create(key, value);
    if (!new_node) return 0;

    new_node->next   = ht->buckets[idx];
    ht->buckets[idx] = new_node;
    ht->size++;
    return 1;
}

int ht_search(hash_table_t *ht, const char *key, int *value)
{
    if (!ht || !key) return 0;

    size_t idx = hash_fn(key, ht->capacity);
    for (ht_node_t *n = ht->buckets[idx]; n; n = n->next) {
        if (strcmp(n->key, key) == 0) {
            if (value) *value = n->value;
            return 1;
        }
    }
    return 0;
}

int ht_delete(hash_table_t *ht, const char *key)
{
    if (!ht || !key) return 0;

    size_t idx = hash_fn(key, ht->capacity);
    ht_node_t **prev_next = &ht->buckets[idx]; /* pointer to previous node's .next */

    for (ht_node_t *n = ht->buckets[idx]; n; n = n->next) {
        if (strcmp(n->key, key) == 0) {
            *prev_next = n->next;  /* unlink */
            node_free(n);
            ht->size--;

            /* Shrink if load factor is too low (keep at least initial cap) */
            double load = (double)ht->size / (double)ht->capacity;
            if (load < HT_LOAD_FACTOR_LOW &&
                ht->capacity > HT_INITIAL_CAPACITY) {
                ht_resize(ht, ht->capacity / HT_SHRINK_FACTOR);
            }
            return 1;
        }
        prev_next = &n->next;
    }
    return 0;  /* key not found */
}

size_t ht_size(const hash_table_t *ht)
{
    return ht ? ht->size : 0;
}

void ht_print(const hash_table_t *ht)
{
    if (!ht) return;

    printf("HashTable [size=%zu, capacity=%zu, load=%.2f]\n",
           ht->size, ht->capacity,
           (double)ht->size / (double)ht->capacity);

    for (size_t i = 0; i < ht->capacity; i++) {
        printf("  [%2zu] ", i);
        if (!ht->buckets[i]) {
            printf("(empty)\n");
            continue;
        }
        for (ht_node_t *n = ht->buckets[i]; n; n = n->next) {
            printf("(\"%s\" -> %d)", n->key, n->value);
            if (n->next) printf(" -> ");
        }
        printf("\n");
    }
}
