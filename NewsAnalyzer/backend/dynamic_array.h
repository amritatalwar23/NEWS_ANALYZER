/*
 * ============================================================
 * FILE: dynamic_array.h
 * PURPOSE: Declares the DynamicArray structure and all
 *          functions that operate on it.
 *
 * WHAT IS A DYNAMIC ARRAY?
 *   An array that automatically grows when it gets full.
 *   It lives on the HEAP (managed with malloc/realloc/free).
 *   Unlike a fixed array (e.g. Article arr[100]), a dynamic
 *   array can hold any number of articles at runtime.
 *
 * WHERE IS IT USED IN THIS PROJECT?
 *   This is our PRIMARY article storage.
 *   Every article loaded will live inside a DynamicArray.
 *   The hash table, graph, and analyzer all reference
 *   articles stored in this array.
 * ============================================================
 */

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

/* We need the Article type */
#include "article.h"

/*
 * INITIAL_CAPACITY: How many Article slots we allocate at startup.
 * We use 2 (intentionally small) so you can SEE the resizing happen
 * during testing. In production, 8 or 16 is more typical.
 */
#define INITIAL_CAPACITY 2

/*
 * ---- THE DynamicArray STRUCT ----
 *
 * This struct holds THREE things:
 *
 *   data     → a POINTER to a block of heap memory
 *              Think of it as: "the actual array lives over there at
 *              this address" — the pointer is just a signpost.
 *
 *   size     → how many articles are currently stored (USED slots)
 *
 *   capacity → how many articles we have ROOM for (TOTAL slots)
 *
 * ANALOGY:
 *   Think of a parking lot.
 *   capacity = total parking spots in the lot
 *   size     = cars currently parked
 *   data     = the address of the parking lot
 *
 *   When the lot is full (size == capacity), we build a bigger
 *   lot (double capacity) and move all cars there (realloc).
 *
 * MEMORY PICTURE:
 *
 *   Stack:                   Heap:
 *   ┌──────────────┐         ┌─────┬─────┬─────┬─────┐
 *   │ data ───────────────►  │ A1  │ A2  │ A3  │ ___ │
 *   │ size     = 3 │         └─────┴─────┴─────┴─────┘
 *   │ capacity = 4 │          ▲
 *   └──────────────┘          malloc'd block (4 Article slots)
 *
 *   The DynamicArray struct itself is small (just 3 fields).
 *   The actual article data lives on the heap.
 */
typedef struct {
    Article *data;    /* Pointer to heap-allocated array of Articles */
    int      size;    /* Number of articles currently stored         */
    int      capacity;/* Total number of slots allocated             */
} DynamicArray;


/* ============================================================
 * FUNCTION PROTOTYPES
 * ============================================================
 */

/*
 * da_init: Initializes a DynamicArray.
 *   Allocates the first block of heap memory.
 *   Sets size = 0 and capacity = initial_capacity.
 *   Returns 1 on success, 0 on failure (malloc failed).
 *
 * Usage: DynamicArray da;
 *        da_init(&da, INITIAL_CAPACITY);
 */
int da_init(DynamicArray *da, int initial_capacity);

/*
 * da_push: Adds an article to the END of the array.
 *   If the array is full (size == capacity), it resizes first.
 *   Returns 1 on success, 0 on failure.
 *
 * Time complexity: O(1) amortized (O(n) only during resize)
 */
int da_push(DynamicArray *da, Article article);

/*
 * da_get: Returns a POINTER to the article at position 'index'.
 *   Returns NULL if index is out of bounds.
 *   We return a pointer (not a copy) so the caller can modify
 *   the article directly if needed.
 *
 * Time complexity: O(1) — direct memory access
 */
Article *da_get(DynamicArray *da, int index);

/*
 * da_set: Replaces the article at position 'index'.
 *   Returns 1 on success, 0 if index is out of bounds.
 *
 * Time complexity: O(1)
 */
int da_set(DynamicArray *da, int index, Article article);

/*
 * da_remove: Removes the article at position 'index'.
 *   Shifts all articles AFTER it one position to the left.
 *   Decrements size. Does NOT reduce capacity.
 *   Returns 1 on success, 0 if out of bounds.
 *
 * Time complexity: O(n) — shifting elements takes linear time
 */
int da_remove(DynamicArray *da, int index);

/*
 * da_resize: Doubles (or sets to) a new capacity.
 *   Called internally by da_push when array is full.
 *   Also callable externally if you know you'll add many items.
 *   Returns 1 on success, 0 on failure (realloc failed).
 *
 * Time complexity: O(n) — realloc may copy all existing data
 */
int da_resize(DynamicArray *da, int new_capacity);

/*
 * da_size: Returns the current number of stored articles.
 * Time complexity: O(1)
 */
int da_size(const DynamicArray *da);

/*
 * da_is_empty: Returns 1 if the array has no articles, 0 otherwise.
 * Time complexity: O(1)
 */
int da_is_empty(const DynamicArray *da);

/*
 * da_print_stats: Prints size, capacity, and fill percentage.
 *   Useful for debugging and understanding memory usage.
 */
void da_print_stats(const DynamicArray *da);

/*
 * da_display_all: Prints a one-line summary of every article.
 */
void da_display_all(const DynamicArray *da);

/*
 * da_free: RELEASES all heap memory back to the OS.
 *   MUST be called when you're done using the array.
 *   After this call, the DynamicArray must NOT be used again
 *   without calling da_init() first.
 *
 *   Forgetting to call da_free() causes a MEMORY LEAK —
 *   the allocated memory is never returned to the OS.
 */
void da_free(DynamicArray *da);

#endif /* DYNAMIC_ARRAY_H */
