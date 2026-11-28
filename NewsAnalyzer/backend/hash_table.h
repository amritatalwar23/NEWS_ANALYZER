/*
 * ============================================================
 * FILE: hash_table.h
 * PURPOSE: Declares a Hash Table that maps string keys to
 *          integer values, using separate chaining for
 *          collision resolution.
 *
 * WHERE IS IT USED IN THIS PROJECT?
 *   1. Article ID index  : key="1"         value=0 (DynamicArray index)
 *   2. Keyword index     : key="apple"     value=article_id
 *   3. Source index      : key="BBC News"  value=article_id
 *
 * COLLISION STRATEGY: Separate Chaining
 *   Each bucket holds a chain (linked list) of HashEntry nodes.
 *   Colliding keys live in the same bucket, chained via ->next.
 * ============================================================
 */

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

/* ---- CONSTANTS ---- */
#define HT_INITIAL_BUCKETS  11    /* Start with 11 buckets (prime number)   */
#define HT_MAX_KEY_LEN     256    /* Maximum length of a key string         */

/*
 * WHY A PRIME NUMBER FOR BUCKET COUNT?
 * When num_buckets is prime, hash values are more evenly spread.
 * Non-prime sizes (like powers of 2) can cause patterns where
 * certain keys always collide. Primes reduce clustering.
 * Common choices: 11, 23, 47, 97, 197, 397...
 */

/*
 * LOAD FACTOR = num_entries / num_buckets
 * When load factor > 0.75, the table is getting full and
 * performance degrades toward O(n).
 * We track this so we know when to consider resizing.
 * (For this project, we won't auto-resize — just warn.)
 */
#define HT_LOAD_FACTOR_WARN 0.75f


/* ============================================================
 * HashEntry STRUCT — one key-value node in a bucket chain
 *
 * MEMORY PICTURE:
 *   ┌──────────────────────────┬───────┬──────────┐
 *   │  key[256]  (string)      │ value │ *next    │
 *   │  "apple"                 │   1   │ ───────► │──► next HashEntry
 *   └──────────────────────────┴───────┴──────────┘
 *
 * Each HashEntry is malloc'd separately on the heap.
 * Entries in the same bucket are linked via ->next.
 * ============================================================
 */
typedef struct HashEntry {
    char             key[HT_MAX_KEY_LEN]; /* The string key               */
    int              value;               /* The associated integer value  */
    struct HashEntry *next;               /* Next entry in same bucket     */
} HashEntry;


/* ============================================================
 * HashTable STRUCT
 *
 * buckets is an ARRAY OF POINTERS — each element is either:
 *   NULL        → that bucket is empty
 *   &HashEntry  → points to first entry in this bucket's chain
 *
 * MEMORY PICTURE:
 *
 *   HashTable:
 *   ┌───────────┬────────────────┬─────────────┐
 *   │ buckets ──│ num_buckets=11 │ num_entries │
 *   └─┼─────────┴────────────────┴─────────────┘
 *     │
 *     ▼
 *   buckets[] array (on heap):
 *   [0] NULL
 *   [1] ──► ["id:1"|0|─►NULL]
 *   [2] ──► ["BBC News"|2|─►NULL]
 *   [3] ──► ["id:3"|2|─►["id:12"|11|─►NULL]]  ← collision chain!
 *   [4] NULL
 *   ...
 *   [10] ──► ["apple"|1|─►NULL]
 * ============================================================
 */
typedef struct {
    HashEntry **buckets;     /* Array of pointers to bucket chains */
    int         num_buckets; /* Total number of buckets            */
    int         num_entries; /* Total key-value pairs stored       */
} HashTable;


/* ============================================================
 * FUNCTION PROTOTYPES
 * ============================================================
 */

/*
 * ht_init: Allocates the bucket array and sets up an empty table.
 *   Uses calloc() — like malloc but initializes all bytes to 0.
 *   This sets all bucket pointers to NULL automatically.
 *   Returns 1 on success, 0 on failure.
 */
int ht_init(HashTable *ht, int num_buckets);

/*
 * ht_hash: Computes the bucket index for a given key string.
 *   Uses the djb2 algorithm — fast and well-distributed.
 *   Returns a value in range [0, num_buckets - 1].
 *
 *   This is PURE FUNCTION — same input always gives same output.
 *   It has no side effects, so it's declared separately.
 */
unsigned int ht_hash(const char *key, int num_buckets);

/*
 * ht_insert: Inserts or UPDATES a key-value pair.
 *   If key already exists → update its value.
 *   If key is new → create a new HashEntry in the bucket.
 *   Returns 1 on success, 0 on failure (malloc failed).
 *   Time complexity: O(1) average, O(n) worst case (all in one bucket).
 */
int ht_insert(HashTable *ht, const char *key, int value);

/*
 * ht_search: Looks up a key and returns its value.
 *   value_out: pointer where the found value will be written.
 *   Returns 1 if found, 0 if not found.
 *   Time complexity: O(1) average, O(n) worst case.
 */
int ht_search(const HashTable *ht, const char *key, int *value_out);

/*
 * ht_contains: Returns 1 if key exists, 0 otherwise.
 *   Simpler than ht_search when you don't need the value.
 */
int ht_contains(const HashTable *ht, const char *key);

/*
 * ht_delete: Removes the entry with the given key.
 *   Returns 1 if deleted, 0 if key not found.
 *   Time complexity: O(1) average.
 */
int ht_delete(HashTable *ht, const char *key);

/*
 * ht_print_stats: Shows table health — entries, buckets,
 *   load factor, empty buckets, and longest chain.
 */
void ht_print_stats(const HashTable *ht);

/*
 * ht_print_buckets: Prints every bucket and its chain.
 *   Shows exactly where collisions occur.
 */
void ht_print_buckets(const HashTable *ht);

/*
 * ht_free: Frees every HashEntry and the bucket array.
 *   Must be called when done. Prevents memory leaks.
 */
void ht_free(HashTable *ht);

#endif /* HASH_TABLE_H */
