/*
 * ============================================================
 * FILE: dynamic_array.c
 * PURPOSE: Implements the DynamicArray — a resizable array
 *          of Article objects stored on the heap.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc(), realloc(), free(), NULL */
#include <string.h>   /* memset() */

#include "dynamic_array.h"
#include "article.h"


/* ============================================================
 * FUNCTION: da_init
 *
 * Initializes a DynamicArray with an initial heap allocation.
 *
 * HOW malloc() WORKS:
 *   malloc(n) asks the OS for n bytes of memory on the HEAP.
 *   It returns a pointer (memory address) to that block,
 *   or NULL if it couldn't allocate (e.g., out of memory).
 *
 *   malloc(initial_capacity * sizeof(Article))
 *   = "give me enough bytes to hold initial_capacity Articles"
 *
 * WHY CAST TO (Article *)?
 *   malloc() returns a "void *" (a pointer to anything).
 *   We cast it to "Article *" so the compiler knows what type
 *   of data we're storing there.
 *   In C99+, the cast is optional but we include it for clarity.
 *
 * RETURNS: 1 = success, 0 = failure
 * ============================================================
 */
int da_init(DynamicArray *da, int initial_capacity) {

    /* Safety check: null pointer or invalid capacity */
    if (da == NULL || initial_capacity <= 0) {
        printf("[ERROR] da_init: Invalid arguments.\n");
        return 0;
    }

    /*
     * malloc asks the OS for memory on the HEAP.
     *
     * sizeof(Article) = size of ONE Article in bytes (~2032 bytes)
     * initial_capacity * sizeof(Article) = total bytes for all slots
     *
     * The returned pointer points to the START of that memory block.
     * We store this address in da->data.
     */
    da->data = (Article *)malloc(initial_capacity * sizeof(Article));

    /*
     * ALWAYS check if malloc succeeded!
     * If the system is out of memory, malloc returns NULL.
     * Using a NULL pointer causes a crash (segmentation fault).
     */
    if (da->data == NULL) {
        printf("[ERROR] da_init: malloc failed. Out of memory?\n");
        da->size     = 0;
        da->capacity = 0;
        return 0;
    }

    /* Set initial values */
    da->size     = 0;              /* No articles stored yet    */
    da->capacity = initial_capacity; /* Slots we have room for  */

    /*
     * Zero out the allocated memory.
     * This fills every byte with 0, so all Article fields
     * start in a clean state (no random garbage values).
     * Not strictly required (we initialize before use anyway),
     * but it's a safe habit.
     */
    memset(da->data, 0, initial_capacity * sizeof(Article));

    printf("[da_init] Array initialized. capacity=%d, size=%d\n",
           da->capacity, da->size);
    return 1;
}


/* ============================================================
 * FUNCTION: da_resize
 *
 * Grows (or shrinks) the heap block to new_capacity slots.
 *
 * HOW realloc() WORKS:
 *   realloc(ptr, new_size) takes an existing malloc'd pointer
 *   and resizes the memory block to new_size bytes.
 *
 *   What actually happens:
 *   CASE 1: Enough free space exists right after the current block.
 *           realloc just extends it in place. Fast!
 *   CASE 2: Not enough space there.
 *           realloc allocates a NEW block elsewhere,
 *           COPIES all old data to the new block,
 *           FREES the old block, and returns the new pointer.
 *
 *   Either way, your existing data is preserved.
 *   This is why we must ALWAYS use the RETURNED pointer — 
 *   the old pointer may now point to freed memory.
 *
 * RETURNS: 1 = success, 0 = failure
 * ============================================================
 */
int da_resize(DynamicArray *da, int new_capacity) {

    if (da == NULL || new_capacity <= 0) {
        printf("[ERROR] da_resize: Invalid arguments.\n");
        return 0;
    }

    if (new_capacity < da->size) {
        printf("[ERROR] da_resize: new_capacity (%d) < current size (%d). "
               "Would lose data!\n", new_capacity, da->size);
        return 0;
    }

    printf("[da_resize] Resizing: capacity %d → %d ...\n",
           da->capacity, new_capacity);

    /*
     * realloc takes the current pointer and new total size in bytes.
     *
     * CRITICAL: We store the result in a TEMPORARY pointer first.
     * Why? If realloc fails, it returns NULL — but the original
     * block is still valid. If we wrote:
     *     da->data = realloc(da->data, ...);
     * and it returned NULL, we'd LOSE the pointer to the old block,
     * causing a memory leak AND a dangling pointer.
     *
     * By using a temp pointer, we can check for NULL before
     * overwriting da->data.
     */
    Article *new_block = (Article *)realloc(da->data,
                                             new_capacity * sizeof(Article));

    if (new_block == NULL) {
        printf("[ERROR] da_resize: realloc failed. Array unchanged.\n");
        return 0;  /* da->data still valid, nothing changed */
    }

    /*
     * Zero out the NEW slots (old data is preserved by realloc).
     * new_block + da->capacity points to the first NEW slot.
     * We clear only the newly added memory.
     */
    if (new_capacity > da->capacity) {
        int extra_slots = new_capacity - da->capacity;
        memset(new_block + da->capacity, 0, extra_slots * sizeof(Article));
    }

    /* Update the struct with the new pointer and new capacity */
    da->data     = new_block;
    da->capacity = new_capacity;

    printf("[da_resize] Done. New capacity=%d, size unchanged at %d\n",
           da->capacity, da->size);
    return 1;
}


/* ============================================================
 * FUNCTION: da_push
 *
 * Adds an Article to the END of the array.
 *
 * STEPS:
 *   1. Check if array is full (size == capacity)
 *   2. If full, DOUBLE the capacity using da_resize
 *   3. Copy the article into data[size]
 *   4. Increment size
 *
 * WHY DOUBLE THE CAPACITY?
 *   If we added 1 slot at a time, adding n articles would
 *   require n resize operations, each copying all existing data.
 *   Total cost: 1 + 2 + 3 + ... + n = O(n²). Very slow!
 *
 *   By DOUBLING, resize happens at: 2, 4, 8, 16, 32...
 *   The total copy work is: 2 + 4 + 8 + ... ≈ 2n = O(n).
 *   Spread across n push operations: O(1) per push on average.
 *   This is called AMORTIZED O(1) time complexity.
 *
 * RETURNS: 1 = success, 0 = failure
 * ============================================================
 */
int da_push(DynamicArray *da, Article article) {

    if (da == NULL) {
        printf("[ERROR] da_push: Null array pointer.\n");
        return 0;
    }

    /* Is the array full? If yes, we must resize before pushing. */
    if (da->size == da->capacity) {
        /*
         * Double the capacity.
         * If capacity is 0 for some reason, set it to 1 first.
         */
        int new_cap = (da->capacity == 0) ? 1 : da->capacity * 2;
        if (!da_resize(da, new_cap)) {
            printf("[ERROR] da_push: Resize failed. Cannot add article.\n");
            return 0;
        }
    }

    /*
     * Copy the article into the next empty slot.
     * da->data[da->size] is the first empty slot.
     *
     * In C, assigning structs copies ALL fields by value.
     * This is a "deep copy" of the Article struct fields
     * (but not dynamically allocated memory inside — there is
     * none yet, since all our Article fields are fixed arrays).
     */
    da->data[da->size] = article;

    /* One more article is now stored */
    da->size++;

    return 1;
}


/* ============================================================
 * FUNCTION: da_get
 *
 * Returns a POINTER to the article at the given index.
 * Returns NULL if the index is out of bounds.
 *
 * WHY RETURN A POINTER?
 *   Returning a pointer lets the caller directly READ or MODIFY
 *   the article in place, without making a copy.
 *   This is efficient for large structs.
 *
 * Time complexity: O(1) — arrays support direct index access.
 * ============================================================
 */
Article *da_get(DynamicArray *da, int index) {

    if (da == NULL) return NULL;

    /*
     * BOUNDS CHECK — very important in C!
     * Unlike Python/Java, C does NOT automatically check bounds.
     * Accessing da->data[-1] or da->data[100] when size=5
     * is UNDEFINED BEHAVIOR — it may crash, corrupt memory,
     * or silently return garbage. Always check bounds manually.
     */
    if (index < 0 || index >= da->size) {
        printf("[ERROR] da_get: Index %d out of bounds (size=%d).\n",
               index, da->size);
        return NULL;
    }

    /*
     * Return the ADDRESS of the article at this index.
     * da->data is a pointer to the first Article.
     * da->data + index moves the pointer by 'index' Articles.
     * &da->data[index] is equivalent and more readable.
     */
    return &da->data[index];
}


/* ============================================================
 * FUNCTION: da_set
 *
 * Replaces the article at the given index with a new one.
 * Returns 1 on success, 0 if index is out of bounds.
 *
 * Time complexity: O(1)
 * ============================================================
 */
int da_set(DynamicArray *da, int index, Article article) {

    if (da == NULL) return 0;

    if (index < 0 || index >= da->size) {
        printf("[ERROR] da_set: Index %d out of bounds (size=%d).\n",
               index, da->size);
        return 0;
    }

    /* Copy the new article over the old one at this index */
    da->data[index] = article;
    return 1;
}


/* ============================================================
 * FUNCTION: da_remove
 *
 * Removes the article at the given index.
 * Shifts all articles AFTER it one position LEFT.
 * Decrements size.
 *
 * EXAMPLE: Remove index 1 from [A0][A1][A2][A3]
 *   Step 1: shift A2 → index 1,  A3 → index 2
 *           [A0][A2][A3][___]
 *   Step 2: size-- (from 4 to 3)
 *           [A0][A2][A3]
 *
 * Time complexity: O(n) — shifting takes linear time in the
 *   worst case (removing from index 0 shifts everything).
 *
 * Note: We do NOT reduce capacity. Memory stays allocated.
 * ============================================================
 */
int da_remove(DynamicArray *da, int index) {

    int i;

    if (da == NULL) return 0;

    if (index < 0 || index >= da->size) {
        printf("[ERROR] da_remove: Index %d out of bounds (size=%d).\n",
               index, da->size);
        return 0;
    }

    printf("[da_remove] Removing article at index %d (ID=%d)...\n",
           index, da->data[index].id);

    /*
     * Shift every element AFTER index one position to the LEFT.
     * This overwrites the removed element.
     *
     * Example: remove index 1 from [A0][A1][A2][A3]
     * i=1: data[1] = data[2]  → [A0][A2][A2][A3]
     * i=2: data[2] = data[3]  → [A0][A2][A3][A3]
     * Then size-- → [A0][A2][A3] (last slot ignored)
     */
    for (i = index; i < da->size - 1; i++) {
        da->data[i] = da->data[i + 1];
    }

    /* Decrease the count of stored articles */
    da->size--;

    printf("[da_remove] Done. New size=%d\n", da->size);
    return 1;
}


/* ============================================================
 * FUNCTION: da_size
 * Returns how many articles are stored. O(1).
 * ============================================================
 */
int da_size(const DynamicArray *da) {
    if (da == NULL) return 0;
    return da->size;
}


/* ============================================================
 * FUNCTION: da_is_empty
 * Returns 1 if no articles are stored, 0 otherwise. O(1).
 * ============================================================
 */
int da_is_empty(const DynamicArray *da) {
    if (da == NULL) return 1;
    return (da->size == 0) ? 1 : 0;
}


/* ============================================================
 * FUNCTION: da_print_stats
 *
 * Prints a visual representation of used vs. allocated slots.
 * This helps you SEE the capacity growing as articles are added.
 * ============================================================
 */
void da_print_stats(const DynamicArray *da) {

    int i;

    if (da == NULL) {
        printf("[da_print_stats] NULL array.\n");
        return;
    }

    printf("  ┌─ DynamicArray State ─────────────────────────────\n");
    printf("  │  Size     (used)      : %d articles\n", da->size);
    printf("  │  Capacity (allocated) : %d slots\n",    da->capacity);

    if (da->capacity > 0) {
        float fill = (float)da->size / (float)da->capacity * 100.0f;
        printf("  │  Fill rate            : %.1f%%\n", fill);
    }

    /* Visual bar: [■■■■□□□□] where ■=used □=empty */
    printf("  │  Visual  : [");
    for (i = 0; i < da->capacity; i++) {
        if (i < da->size)
            printf("■");   /* filled slot */
        else
            printf("□");   /* empty slot  */
    }
    printf("]\n");
    printf("  └──────────────────────────────────────────────────\n");
}


/* ============================================================
 * FUNCTION: da_display_all
 *
 * Prints a one-line summary of every article in the array.
 * ============================================================
 */
void da_display_all(const DynamicArray *da) {

    int i;

    if (da == NULL || da->size == 0) {
        printf("  (array is empty)\n");
        return;
    }

    printf("  %-5s %-53s | %-18s | %s\n",
           "ID", "HEADLINE", "SOURCE", "PRIORITY");
    printf("  ");
    for (i = 0; i < 90; i++) printf("-");
    printf("\n");

    for (i = 0; i < da->size; i++) {
        display_article_brief(&da->data[i]);
    }

    printf("  ");
    for (i = 0; i < 90; i++) printf("-");
    printf("\n");
}


/* ============================================================
 * FUNCTION: da_free
 *
 * Releases ALL heap memory held by the DynamicArray.
 *
 * WHY THIS IS CRITICAL:
 *   Every malloc() MUST have a matching free().
 *   If we don't free, the OS thinks the memory is still in use
 *   even after our program ends. This is a MEMORY LEAK.
 *   For small programs it's harmless. For long-running programs
 *   (like servers), memory leaks cause the system to slow down
 *   and eventually crash.
 *
 * AFTER free():
 *   da->data is set to NULL (a "null pointer").
 *   This prevents "use after free" bugs — accidentally using
 *   memory that has been returned to the OS.
 * ============================================================
 */
void da_free(DynamicArray *da) {

    if (da == NULL) return;

    if (da->data != NULL) {
        /*
         * free() tells the OS: "I'm done with this memory block.
         * You can use it for something else."
         * After this call, da->data points to memory we no longer own.
         */
        free(da->data);

        /*
         * Set to NULL IMMEDIATELY after freeing.
         * This turns any accidental later access into a detectable
         * NULL dereference (crash), rather than silent corruption.
         */
        da->data = NULL;
    }

    da->size     = 0;
    da->capacity = 0;

    printf("[da_free] Memory released. Array reset.\n");
}
