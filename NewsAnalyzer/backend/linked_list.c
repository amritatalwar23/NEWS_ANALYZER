/*
 * ============================================================
 * FILE: linked_list.c
 * PURPOSE: Implements the singly linked list.
 *          Every node is individually malloc'd on the heap.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc(), free(), NULL */

#include "linked_list.h"


/* ============================================================
 * INTERNAL HELPER: create_node
 *
 * Creates ONE new node on the heap and returns its address.
 * This function is static — it's private to this file.
 * "static" means: "only this .c file can call this function."
 *
 * HOW MALLOC WORKS FOR A NODE:
 *   malloc(sizeof(ListNode)) asks the OS for exactly enough
 *   bytes to hold one ListNode (8 bytes on 32-bit systems).
 *   It returns a pointer to that memory.
 *
 *   BEFORE:  Heap [...free memory...]
 *   CALL:    malloc(8 bytes)
 *   AFTER:   Heap [...][8 bytes reserved][free memory...]
 *                        ↑ pointer returned
 *
 * RETURNS: pointer to the new node, or NULL if malloc fails.
 * ============================================================
 */
static ListNode *create_node(int data) {

    /*
     * malloc(sizeof(ListNode))
     *   sizeof(ListNode) = size of one ListNode in bytes
     *   We cast to (ListNode *) to tell the compiler
     *   this pointer points to a ListNode.
     */
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));

    /* Always check if malloc succeeded */
    if (node == NULL) {
        printf("[ERROR] create_node: malloc failed.\n");
        return NULL;
    }

    node->data = data;    /* Store the article ID         */
    node->next = NULL;    /* New node has no next yet     */

    return node;
}


/* ============================================================
 * FUNCTION: ll_init
 *
 * Sets head to NULL and size to 0.
 * An empty list has NO nodes — head points to nothing (NULL).
 *
 * MEMORY PICTURE AFTER INIT:
 *   LinkedList:
 *   ┌──────────┬──────────┐
 *   │ head=NULL│ size=0   │
 *   └──────────┴──────────┘
 *   (no nodes exist yet — they'll be malloc'd when inserted)
 * ============================================================
 */
void ll_init(LinkedList *ll) {
    if (ll == NULL) return;
    ll->head = NULL;
    ll->size = 0;
}


/* ============================================================
 * FUNCTION: ll_insert_front
 *
 * Inserts a new node at the FRONT of the list. O(1).
 *
 * STEPS:
 *   1. Create a new node
 *   2. Set new_node->next = current head
 *   3. Update head = new_node
 *   4. Increment size
 *
 * VISUAL EXAMPLE:
 *   Before: head → [3|•]──→[7|NULL]
 *   Insert 1 at front:
 *   Step 1: new_node = [1|NULL]
 *   Step 2: new_node->next = head   → [1|•]──→[3|•]──→[7|NULL]
 *   Step 3: head = new_node         → head points to [1|...]
 *   After:  head → [1|•]──→[3|•]──→[7|NULL]
 *
 * WHY IS THIS O(1)?
 *   We don't traverse the list at all. We only touch two
 *   pointers: new_node->next and head. Constant work.
 * ============================================================
 */
int ll_insert_front(LinkedList *ll, int data) {

    if (ll == NULL) return 0;

    /* Step 1: Create the new node */
    ListNode *new_node = create_node(data);
    if (new_node == NULL) return 0;

    /*
     * Step 2: Point new node's next at the CURRENT head.
     * If the list was empty, ll->head is NULL,
     * so new_node->next = NULL. That's correct — it becomes
     * the only node and its next is NULL.
     */
    new_node->next = ll->head;

    /* Step 3: The new node is now the head */
    ll->head = new_node;

    /* Step 4: One more node in the list */
    ll->size++;

    return 1;
}


/* ============================================================
 * FUNCTION: ll_insert_back
 *
 * Inserts a new node at the END of the list. O(n).
 *
 * STEPS:
 *   1. Create a new node
 *   2. If list is empty, new node becomes the head
 *   3. Otherwise, TRAVERSE to the last node
 *   4. Set last_node->next = new_node
 *
 * VISUAL EXAMPLE:
 *   Before: head → [1|•]──→[3|NULL]
 *   Insert 7 at back:
 *   Step 1: new_node = [7|NULL]
 *   Step 3: traverse: current → [1], current→next=[3],
 *                     [3]->next=NULL, so [3] is the last
 *   Step 4: [3]->next = new_node
 *   After:  head → [1|•]──→[3|•]──→[7|NULL]
 *
 * WHY TRAVERSE?
 *   We don't have a "tail" pointer in our struct.
 *   To add to the back, we must walk to the end. O(n).
 *   (A "tail pointer" optimization would make this O(1) —
 *    we might add it later if performance is needed.)
 * ============================================================
 */
int ll_insert_back(LinkedList *ll, int data) {

    if (ll == NULL) return 0;

    /* Step 1: Create the new node */
    ListNode *new_node = create_node(data);
    if (new_node == NULL) return 0;

    /* Step 2: Special case — list is empty */
    if (ll->head == NULL) {
        ll->head = new_node;
        ll->size++;
        return 1;
    }

    /*
     * Step 3: Traverse to the LAST node.
     *
     * We use a "current" pointer as a cursor.
     * We start at head and keep moving: current = current->next
     * We stop when current->next is NULL (we're at the last node).
     *
     * POINTER WALK VISUALIZED:
     *   current = head → [1|•]──→[3|•]──→[5|NULL]
     *   current->next = [3], not NULL → move: current = [3]
     *   current->next = [5], not NULL → move: current = [5]
     *   current->next = NULL → STOP. current IS the last node.
     */
    ListNode *current = ll->head;
    while (current->next != NULL) {
        current = current->next;   /* Move one step forward */
    }

    /* Step 4: Link the last node to our new node */
    current->next = new_node;

    ll->size++;
    return 1;
}


/* ============================================================
 * FUNCTION: ll_search
 *
 * Traverses the list looking for 'data'. O(n).
 * Returns 1 if found, 0 if not.
 *
 * TRAVERSAL PATTERN (the standard pattern for all traversal):
 *   ListNode *current = ll->head;
 *   while (current != NULL) {
 *       // examine current->data
 *       current = current->next;  // move forward
 *   }
 *   // Loop ends when current reaches NULL (end of list)
 * ============================================================
 */
int ll_search(const LinkedList *ll, int data) {

    if (ll == NULL) return 0;

    ListNode *current = ll->head;

    while (current != NULL) {
        if (current->data == data) {
            return 1;   /* Found! */
        }
        current = current->next;
    }

    return 0;   /* Not found */
}


/* ============================================================
 * FUNCTION: ll_delete
 *
 * Removes the FIRST node with the given data value. O(n).
 * Returns 1 if deleted, 0 if not found.
 *
 * THE "PREVIOUS POINTER" TECHNIQUE:
 *   To delete a node, we need to update the PREVIOUS node's
 *   next pointer to skip over the deleted node.
 *
 *   We use TWO pointers walking in tandem:
 *     prev    → one step BEHIND current
 *     current → the node we're currently examining
 *
 * VISUAL EXAMPLE: Delete node with data=3
 *   head → [1|•]──→[3|•]──→[7|NULL]
 *
 *   Initial: prev=NULL, current=[1]
 *   [1]->data ≠ 3 → prev=[1], current=[3]
 *   [3]->data == 3 → FOUND!
 *
 *   prev ([1]) is NOT NULL, so:
 *     prev->next = current->next    → [1]->next = [7]
 *   free(current)                   → [3] released
 *
 *   Result: head → [1|•]──→[7|NULL]
 *
 * SPECIAL CASE: Deleting the HEAD node
 *   prev stays NULL. When found:
 *     ll->head = current->next
 *   free(current)
 * ============================================================
 */
int ll_delete(LinkedList *ll, int data) {

    if (ll == NULL || ll->head == NULL) return 0;

    ListNode *prev    = NULL;
    ListNode *current = ll->head;

    /* Traverse looking for the node to delete */
    while (current != NULL) {

        if (current->data == data) {

            /* FOUND — now remove it */
            if (prev == NULL) {
                /*
                 * We're deleting the HEAD node.
                 * Move head to the second node.
                 */
                ll->head = current->next;
            } else {
                /*
                 * We're deleting a middle or tail node.
                 * prev->next jumps OVER the deleted node.
                 */
                prev->next = current->next;
            }

            /*
             * Release the memory of the deleted node.
             * After free(), 'current' is a "dangling pointer"
             * (points to freed memory). We set it to NULL
             * immediately to prevent accidental use.
             */
            free(current);
            current = NULL;

            ll->size--;
            return 1;   /* Deletion successful */
        }

        /* Not found yet — advance both pointers */
        prev    = current;
        current = current->next;
    }

    return 0;   /* Not found in the list */
}


/* ============================================================
 * FUNCTION: ll_get_at
 *
 * Returns the data at the given index (0 = first node). O(n).
 * Returns -1 if index is out of bounds.
 * ============================================================
 */
int ll_get_at(const LinkedList *ll, int index) {

    int i;

    if (ll == NULL || index < 0 || index >= ll->size) {
        return -1;
    }

    ListNode *current = ll->head;
    for (i = 0; i < index; i++) {
        current = current->next;
    }

    return current->data;
}


/* ============================================================
 * FUNCTION: ll_size
 * Returns node count. O(1) — we maintain a size counter.
 * ============================================================
 */
int ll_size(const LinkedList *ll) {
    if (ll == NULL) return 0;
    return ll->size;
}


/* ============================================================
 * FUNCTION: ll_is_empty
 * Returns 1 if list has no nodes, else 0.
 * ============================================================
 */
int ll_is_empty(const LinkedList *ll) {
    if (ll == NULL) return 1;
    return (ll->size == 0) ? 1 : 0;
}


/* ============================================================
 * FUNCTION: ll_print
 *
 * Prints the list in a visual format:
 *   head → [1] → [3] → [7] → NULL
 *
 * This helps you visualize the chain of pointers.
 * ============================================================
 */
void ll_print(const LinkedList *ll) {

    if (ll == NULL) {
        printf("  (null list)\n");
        return;
    }

    printf("  head");

    if (ll->head == NULL) {
        printf(" → NULL  (empty list, size=0)\n");
        return;
    }

    ListNode *current = ll->head;
    while (current != NULL) {
        printf(" → [%d]", current->data);
        current = current->next;
    }

    printf(" → NULL   (size=%d)\n", ll->size);
}


/* ============================================================
 * FUNCTION: ll_free
 *
 * Frees EVERY node in the list one by one.
 *
 * WHY CAN'T WE JUST FREE THE HEAD?
 *   Each node was malloc'd SEPARATELY. The heap doesn't know
 *   they're connected — it only knows about individual
 *   allocations. We must free each node individually.
 *
 * SAFE TRAVERSAL PATTERN FOR FREEING:
 *   We use a 'next_node' variable to save the next pointer
 *   BEFORE freeing the current node. After free(), the memory
 *   is gone — we can't read current->next anymore.
 *
 * VISUAL:
 *   head → [1|•]──→[3|•]──→[7|NULL]
 *
 *   Step 1: current=[1], save next_node=[3], free([1])
 *   Step 2: current=[3], save next_node=[7], free([3])
 *   Step 3: current=[7], save next_node=NULL, free([7])
 *   Step 4: current=NULL → loop ends
 * ============================================================
 */
void ll_free(LinkedList *ll) {

    if (ll == NULL) return;

    ListNode *current   = ll->head;
    ListNode *next_node = NULL;

    while (current != NULL) {
        next_node = current->next;   /* Save BEFORE freeing */
        free(current);               /* Release this node   */
        current   = next_node;       /* Move to saved next  */
    }

    /* Reset the struct to empty state */
    ll->head = NULL;
    ll->size = 0;
}
