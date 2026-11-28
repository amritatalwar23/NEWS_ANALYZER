/*
 * ============================================================
 * FILE: linked_list.h
 * PURPOSE: Declares a singly linked list that stores integer
 *          values (article IDs).
 *
 * WHERE IS IT USED IN THIS PROJECT?
 *   Phase 5  — Hash Table buckets (separate chaining)
 *   Phase 11 — Graph adjacency lists (neighbor article IDs)
 *
 * WHY INTEGER (int) DATA?
 *   We store article IDs. The actual Article structs live
 *   in the DynamicArray. Any module that needs an article
 *   looks it up by ID in the DynamicArray.
 *   This avoids duplicating large Article structs everywhere.
 * ============================================================
 */

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

/* ============================================================
 * THE NODE STRUCT
 *
 * A node is the BUILDING BLOCK of a linked list.
 * It contains two things:
 *   1. data  — the actual value (an article ID integer)
 *   2. next  — a POINTER to the next node in the list
 *
 * MEMORY PICTURE OF ONE NODE:
 *   ┌──────────┬──────────┐
 *   │  data    │  next    │
 *   │  (int)   │ (ptr)    │
 *   │   4 B    │   4 B    │
 *   └──────────┴──────────┘
 *   Total: 8 bytes per node (on a 32-bit system)
 *
 * WHY "struct ListNode *next" instead of "ListNode *next"?
 *   Inside the struct definition, the typedef alias "ListNode"
 *   does not exist yet — it gets created only after the closing
 *   brace. But "struct ListNode" IS already known to the compiler
 *   because we started with "typedef struct ListNode {".
 *   So inside the struct, we must write "struct ListNode *next".
 * ============================================================
 */
typedef struct ListNode {
    int              data;   /* Stores an article ID           */
    struct ListNode *next;   /* Pointer to the next node       */
} ListNode;

/* ============================================================
 * THE LINKED LIST STRUCT
 *
 * We wrap the list in a struct that holds:
 *   head → pointer to the FIRST node (NULL if list is empty)
 *   size → how many nodes are currently in the list
 *
 * MEMORY PICTURE:
 *
 *   LinkedList (on stack/heap):
 *   ┌──────────┬──────────┐
 *   │  head ───┼──────────┼──→ [5|•]──→[3|•]──→[7|NULL]
 *   │  size=3  │          │      node1   node2   node3
 *   └──────────┴──────────┘
 *
 *   The LinkedList struct itself is small (just 2 fields).
 *   The actual nodes live on the HEAP (each malloc'd separately).
 * ============================================================
 */
typedef struct {
    ListNode *head;   /* Pointer to first node. NULL = empty list */
    int       size;   /* Number of nodes currently in the list    */
} LinkedList;


/* ============================================================
 * FUNCTION PROTOTYPES
 * ============================================================
 */

/*
 * ll_init: Sets up an empty linked list.
 *   head = NULL (no nodes yet)
 *   size = 0
 */
void ll_init(LinkedList *ll);

/*
 * ll_insert_front: Inserts a new node at the BEGINNING.
 *   New node becomes the new head.
 *   Time complexity: O(1) — no traversal needed.
 *   Returns 1 on success, 0 on malloc failure.
 */
int ll_insert_front(LinkedList *ll, int data);

/*
 * ll_insert_back: Inserts a new node at the END.
 *   Must traverse the entire list to find the last node.
 *   Time complexity: O(n).
 *   Returns 1 on success, 0 on malloc failure.
 */
int ll_insert_back(LinkedList *ll, int data);

/*
 * ll_search: Checks if a value exists in the list.
 *   Returns 1 if found, 0 if not found.
 *   Time complexity: O(n) — may need to scan entire list.
 */
int ll_search(const LinkedList *ll, int data);

/*
 * ll_delete: Removes the FIRST node containing 'data'.
 *   Returns 1 if deleted, 0 if not found.
 *   Time complexity: O(n).
 */
int ll_delete(LinkedList *ll, int data);

/*
 * ll_get_at: Returns the data value at position 'index'.
 *   Returns -1 if index is out of bounds.
 *   Time complexity: O(n) — must traverse to position.
 */
int ll_get_at(const LinkedList *ll, int index);

/*
 * ll_size: Returns the number of nodes. O(1).
 */
int ll_size(const LinkedList *ll);

/*
 * ll_is_empty: Returns 1 if the list has no nodes, else 0. O(1).
 */
int ll_is_empty(const LinkedList *ll);

/*
 * ll_print: Prints the list visually.
 *   Example: head → [1] → [3] → [7] → NULL
 */
void ll_print(const LinkedList *ll);

/*
 * ll_free: Frees every node in the list.
 *   MUST be called when done to prevent memory leaks.
 *   Each node was malloc'd separately, so each must be free'd.
 */
void ll_free(LinkedList *ll);

#endif /* LINKED_LIST_H */
