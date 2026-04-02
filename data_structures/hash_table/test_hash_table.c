#include "hash_table.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

/* -------------------------------------------------------
 * Simple test framework macros
 * ------------------------------------------------------- */
static int  g_passed = 0;
static int  g_failed = 0;

#define TEST(name)        printf("\n=== %s ===\n", (name))
#define EXPECT(cond, msg) \
    do { \
        if (cond) { printf("  [PASS] %s\n", (msg)); g_passed++; } \
        else      { printf("  [FAIL] %s  (line %d)\n", (msg), __LINE__); g_failed++; } \
    } while (0)

/* -------------------------------------------------------
 * Tests
 * ------------------------------------------------------- */

static void test_create_destroy(void)
{
    TEST("Create & Destroy");

    hash_table_t *ht = ht_create();
    EXPECT(ht != NULL,           "ht_create returns non-NULL");
    EXPECT(ht_size(ht) == 0,     "initial size is 0");
    ht_destroy(ht);
    EXPECT(1,                    "ht_destroy does not crash");
}

static void test_insert_search(void)
{
    TEST("Insert & Search");

    hash_table_t *ht = ht_create();
    int val;

    /* Insert three items */
    EXPECT(ht_insert(ht, "apple",  1), "insert 'apple'");
    EXPECT(ht_insert(ht, "banana", 2), "insert 'banana'");
    EXPECT(ht_insert(ht, "cherry", 3), "insert 'cherry'");
    EXPECT(ht_size(ht) == 3,           "size is 3 after 3 inserts");

    /* Search existing keys */
    EXPECT(ht_search(ht, "apple",  &val) && val == 1, "search 'apple' -> 1");
    EXPECT(ht_search(ht, "banana", &val) && val == 2, "search 'banana' -> 2");
    EXPECT(ht_search(ht, "cherry", &val) && val == 3, "search 'cherry' -> 3");

    /* Search non-existent key */
    EXPECT(!ht_search(ht, "grape", &val), "search 'grape' -> not found");

    ht_destroy(ht);
}

static void test_update(void)
{
    TEST("Update existing key");

    hash_table_t *ht = ht_create();
    int val;

    ht_insert(ht, "score", 10);
    EXPECT(ht_search(ht, "score", &val) && val == 10, "initial value 10");

    ht_insert(ht, "score", 99);  /* update */
    EXPECT(ht_search(ht, "score", &val) && val == 99, "updated value 99");
    EXPECT(ht_size(ht) == 1,                          "size stays 1 after update");

    ht_destroy(ht);
}

static void test_delete(void)
{
    TEST("Delete");

    hash_table_t *ht = ht_create();
    int val;

    ht_insert(ht, "x", 42);
    ht_insert(ht, "y", 43);

    EXPECT(ht_delete(ht, "x"),            "delete 'x' succeeds");
    EXPECT(!ht_search(ht, "x", &val),     "'x' no longer found");
    EXPECT(ht_search(ht, "y", &val) && val == 43, "'y' still present");
    EXPECT(ht_size(ht) == 1,              "size is 1 after delete");

    EXPECT(!ht_delete(ht, "x"),           "delete non-existent key returns 0");

    ht_destroy(ht);
}

static void test_resize_grow(void)
{
    TEST("Resize (grow) under heavy load");

    hash_table_t *ht = ht_create();

    /* Insert 20 items – should trigger at least one resize */
    char key[16];
    for (int i = 0; i < 20; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        ht_insert(ht, key, i * 10);
    }

    EXPECT(ht_size(ht) == 20, "size is 20 after 20 inserts");

    /* Verify all values are still correct after resize */
    int ok = 1, val;
    for (int i = 0; i < 20; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        if (!ht_search(ht, key, &val) || val != i * 10) { ok = 0; break; }
    }
    EXPECT(ok, "all 20 key-value pairs intact after resize");

    ht_destroy(ht);
}

static void test_resize_shrink(void)
{
    TEST("Resize (shrink) after mass delete");

    hash_table_t *ht = ht_create();
    char key[16];

    for (int i = 0; i < 20; i++) {
        snprintf(key, sizeof(key), "item_%d", i);
        ht_insert(ht, key, i);
    }

    /* Delete all but 2 items */
    for (int i = 0; i < 18; i++) {
        snprintf(key, sizeof(key), "item_%d", i);
        ht_delete(ht, key);
    }

    EXPECT(ht_size(ht) == 2, "size is 2 after 18 deletes");

    int val;
    EXPECT(ht_search(ht, "item_18", &val) && val == 18, "item_18 still correct");
    EXPECT(ht_search(ht, "item_19", &val) && val == 19, "item_19 still correct");

    ht_destroy(ht);
}

static void test_hash_collision(void)
{
    TEST("Collision handling (multiple keys same bucket)");

    /* We can force collisions by using a tiny table; since we control
       the initial capacity (8) and djb2, we rely on statistical chance.
       Insert many short numeric keys to ensure collisions occur. */
    hash_table_t *ht = ht_create();
    const char *keys[] = {"a","b","c","d","e","f","g","h"};
    for (int i = 0; i < 8; i++)
        ht_insert(ht, keys[i], i);

    int ok = 1, val;
    for (int i = 0; i < 8; i++) {
        if (!ht_search(ht, keys[i], &val) || val != i) { ok = 0; break; }
    }
    EXPECT(ok, "all keys retrieved correctly despite potential collisions");

    ht_destroy(ht);
}

static void test_null_safety(void)
{
    TEST("NULL safety");

    EXPECT(!ht_insert(NULL, "k", 1),   "insert into NULL table returns 0");
    EXPECT(!ht_search(NULL, "k", NULL),"search in NULL table returns 0");
    EXPECT(!ht_delete(NULL, "k"),      "delete from NULL table returns 0");
    EXPECT(ht_size(NULL) == 0,         "size of NULL table is 0");

    hash_table_t *ht = ht_create();
    EXPECT(!ht_insert(ht, NULL, 1),    "insert NULL key returns 0");
    EXPECT(!ht_search(ht, NULL, NULL), "search NULL key returns 0");
    EXPECT(!ht_delete(ht, NULL),       "delete NULL key returns 0");
    ht_destroy(ht);
}

/* -------------------------------------------------------
 * Visualisation demo (not a test)
 * ------------------------------------------------------- */
static void demo_print(void)
{
    printf("\n=== Visual Demo ===\n");
    hash_table_t *ht = ht_create();

    const char *words[] = {"hash","table","interview","prepare","data","structure"};
    int vals[]          = { 1,     2,       3,          4,        5,     6 };
    for (int i = 0; i < 6; i++)
        ht_insert(ht, words[i], vals[i]);

    ht_print(ht);
    ht_destroy(ht);
}

/* -------------------------------------------------------
 * main
 * ------------------------------------------------------- */
int main(void)
{
    printf("========================================\n");
    printf("  Hash Table Test Suite\n");
    printf("========================================\n");

    test_create_destroy();
    test_insert_search();
    test_update();
    test_delete();
    test_resize_grow();
    test_resize_shrink();
    test_hash_collision();
    test_null_safety();
    demo_print();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", g_passed, g_failed);
    printf("========================================\n");

    return g_failed > 0 ? 1 : 0;
}
