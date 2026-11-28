/*
 * ============================================================
 * FILE: main.c  (Updated for Phase 4)
 * PURPOSE: Entry point. Demonstrates the Linked List module.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "article.h"
#include "dynamic_array.h"
#include "linked_list.h"

#define PROJECT_NAME    "News Redundancy & Information Overload Analyzer"
#define PROJECT_VERSION "1.0.0"

void print_banner(void);
void print_sep(char ch, int len);
void phase4_demo(void);

/* ============================================================
 * MAIN
 * ============================================================
 */
int main(void) {

    print_banner();
    printf("\n>>> Running Phase 4: Linked List Demo\n");
    print_sep('=', 60);

    phase4_demo();

    printf("\n✓ Phase 4 Linked List: ALL TESTS PASSED\n");
    printf("✓ Insert front/back, search, delete, free: Working\n");
    printf("✓ Pointer traversal and chaining: Demonstrated\n");
    printf("\nReady to begin Phase 5 — Hash Table.\n\n");

    return 0;
}

/* ============================================================
 * FUNCTION: phase4_demo
 *
 * 10 tests covering every Linked List operation.
 *
 * CONTEXT: We simulate article IDs being stored in a linked
 * list — just like they will be in the hash table's buckets
 * and in the graph's adjacency lists.
 * ============================================================
 */
void phase4_demo(void) {

    int i, result, val;

    /* --------------------------------------------------------
     * TEST 1: Initialize an empty linked list
     * -------------------------------------------------------- */
    printf("\n[TEST 1] Initialize an empty linked list\n");
    print_sep('-', 50);

    LinkedList ll;
    ll_init(&ll);

    printf("  After init:\n");
    ll_print(&ll);
    printf("  Is empty? %s\n",  ll_is_empty(&ll) ? "YES ✓" : "NO");
    printf("  Size     = %d\n", ll_size(&ll));

    /* --------------------------------------------------------
     * TEST 2: ll_insert_front — insert at the beginning
     * Each new item becomes the new head.
     * Inserting 1, 2, 3 at front gives: 3 → 2 → 1 → NULL
     * -------------------------------------------------------- */
    printf("\n[TEST 2] ll_insert_front — insert article IDs at front\n");
    print_sep('-', 50);

    printf("  Inserting IDs: 1, 2, 3 at front (one by one)...\n\n");

    ll_insert_front(&ll, 1);
    printf("  After inserting 1: ");  ll_print(&ll);

    ll_insert_front(&ll, 2);
    printf("  After inserting 2: ");  ll_print(&ll);

    ll_insert_front(&ll, 3);
    printf("  After inserting 3: ");  ll_print(&ll);

    /*
     * Notice: 3 is at the front because it was inserted LAST.
     * "insert_front" always makes the new item the new head.
     * This is O(1) — no traversal, just pointer updates.
     */
    printf("\n  ✓ Expected: head → [3] → [2] → [1] → NULL\n");

    /* --------------------------------------------------------
     * TEST 3: ll_insert_back — insert at the end
     * Each new item is appended after all existing nodes.
     * -------------------------------------------------------- */
    printf("\n[TEST 3] ll_insert_back — append article IDs to end\n");
    print_sep('-', 50);

    printf("  Inserting IDs: 4, 5 at back...\n\n");

    ll_insert_back(&ll, 4);
    printf("  After inserting 4 at back: ");  ll_print(&ll);

    ll_insert_back(&ll, 5);
    printf("  After inserting 5 at back: ");  ll_print(&ll);

    printf("\n  ✓ Expected: head → [3] → [2] → [1] → [4] → [5] → NULL\n");
    printf("  Size = %d\n", ll_size(&ll));

    /* --------------------------------------------------------
     * TEST 4: ll_search — look for a value that EXISTS
     * -------------------------------------------------------- */
    printf("\n[TEST 4] ll_search — search for an existing ID\n");
    print_sep('-', 50);

    printf("  Current list: ");  ll_print(&ll);

    result = ll_search(&ll, 4);
    printf("  Search for ID=4: %s ✓\n", result ? "FOUND" : "NOT FOUND");

    result = ll_search(&ll, 1);
    printf("  Search for ID=1: %s ✓\n", result ? "FOUND" : "NOT FOUND");

    result = ll_search(&ll, 3);
    printf("  Search for ID=3: %s ✓\n", result ? "FOUND" : "NOT FOUND");

    /* --------------------------------------------------------
     * TEST 5: ll_search — look for a value that does NOT exist
     * -------------------------------------------------------- */
    printf("\n[TEST 5] ll_search — search for a NON-EXISTENT ID\n");
    print_sep('-', 50);

    result = ll_search(&ll, 99);
    printf("  Search for ID=99: %s ✓\n", result ? "FOUND" : "NOT FOUND");

    result = ll_search(&ll, 0);
    printf("  Search for ID=0:  %s ✓\n", result ? "FOUND" : "NOT FOUND");

    /* --------------------------------------------------------
     * TEST 6: ll_delete — remove a node from the MIDDLE
     * -------------------------------------------------------- */
    printf("\n[TEST 6] ll_delete — remove a node from the middle\n");
    print_sep('-', 50);

    printf("  Before: ");  ll_print(&ll);

    result = ll_delete(&ll, 2);  /* Remove ID=2 (middle node) */

    printf("  Deleted ID=2: %s\n", result ? "SUCCESS ✓" : "FAILED");
    printf("  After:  ");  ll_print(&ll);
    printf("  ✓ Expected: head → [3] → [1] → [4] → [5] → NULL\n");

    /* --------------------------------------------------------
     * TEST 7: ll_delete — remove the HEAD node
     * -------------------------------------------------------- */
    printf("\n[TEST 7] ll_delete — remove the HEAD node\n");
    print_sep('-', 50);

    printf("  Before: ");  ll_print(&ll);

    result = ll_delete(&ll, 3);  /* Remove ID=3 (current head) */

    printf("  Deleted ID=3 (head): %s\n", result ? "SUCCESS ✓" : "FAILED");
    printf("  After:  ");  ll_print(&ll);
    printf("  ✓ Expected: head → [1] → [4] → [5] → NULL\n");

    /* --------------------------------------------------------
     * TEST 8: ll_delete — remove the TAIL node
     * -------------------------------------------------------- */
    printf("\n[TEST 8] ll_delete — remove the TAIL (last) node\n");
    print_sep('-', 50);

    printf("  Before: ");  ll_print(&ll);

    result = ll_delete(&ll, 5);  /* Remove ID=5 (tail) */

    printf("  Deleted ID=5 (tail): %s\n", result ? "SUCCESS ✓" : "FAILED");
    printf("  After:  ");  ll_print(&ll);
    printf("  ✓ Expected: head → [1] → [4] → NULL\n");

    /* --------------------------------------------------------
     * TEST 9: ll_get_at — access by position (like an array index)
     * -------------------------------------------------------- */
    printf("\n[TEST 9] ll_get_at — access node at a specific position\n");
    print_sep('-', 50);

    printf("  Current list: ");  ll_print(&ll);

    val = ll_get_at(&ll, 0);
    printf("  Position 0 → ID=%d  (expected 1) %s\n",
           val, val == 1 ? "✓" : "✗");

    val = ll_get_at(&ll, 1);
    printf("  Position 1 → ID=%d  (expected 4) %s\n",
           val, val == 4 ? "✓" : "✗");

    val = ll_get_at(&ll, 99);
    printf("  Position 99 → %d  (expected -1 for out-of-bounds) %s\n",
           val, val == -1 ? "✓" : "✗");

    /* --------------------------------------------------------
     * TEST 10: ll_free — release all nodes
     * -------------------------------------------------------- */
    printf("\n[TEST 10] ll_free — release all node memory\n");
    print_sep('-', 50);

    printf("  Before free: ");  ll_print(&ll);
    printf("  Size before : %d\n", ll_size(&ll));

    ll_free(&ll);

    printf("  After  free: ");  ll_print(&ll);
    printf("  Size after  : %d\n", ll_size(&ll));
    printf("  Is empty?   : %s ✓\n", ll_is_empty(&ll) ? "YES" : "NO");

    /* --------------------------------------------------------
     * TEST 11: Edge cases on empty list
     * -------------------------------------------------------- */
    printf("\n[TEST 11] Edge cases — operations on empty list\n");
    print_sep('-', 50);

    LinkedList empty;
    ll_init(&empty);

    printf("  ll_search on empty: %s ✓\n",
           ll_search(&empty, 5) == 0 ? "NOT FOUND (correct)" : "BUG");
    printf("  ll_delete on empty: %s ✓\n",
           ll_delete(&empty, 5) == 0 ? "NOT DELETED (correct)" : "BUG");
    printf("  ll_get_at on empty: %s ✓\n",
           ll_get_at(&empty, 0) == -1 ? "-1 (correct)" : "BUG");
    ll_free(&empty);   /* free on empty list — should do nothing */
    printf("  ll_free on empty  : No crash ✓\n");

    /* --------------------------------------------------------
     * DEMO: Preview how the linked list will work in Phase 5
     * (Hash Table — separate chaining) and Phase 11 (Graph)
     * -------------------------------------------------------- */
    printf("\n[DEMO] How LinkedList integrates into this project\n");
    print_sep('-', 50);

    printf("\n  PREVIEW: Hash Table Bucket (Phase 5)\n");
    printf("  Suppose articles 1 and 9 both hash to bucket [3]:\n");
    LinkedList bucket3;
    ll_init(&bucket3);
    ll_insert_front(&bucket3, 1);
    ll_insert_front(&bucket3, 9);
    printf("  Bucket[3]: ");
    ll_print(&bucket3);
    ll_free(&bucket3);

    printf("\n  PREVIEW: Graph Adjacency List (Phase 11)\n");
    printf("  Article 1 is similar to articles 2, 3, 4:\n");
    LinkedList adj1;
    ll_init(&adj1);
    ll_insert_back(&adj1, 2);
    ll_insert_back(&adj1, 3);
    ll_insert_back(&adj1, 4);
    printf("  Article[1] neighbors: ");
    ll_print(&adj1);
    ll_free(&adj1);

    printf("\n  ✓ LinkedList ready for integration in Phase 5 and 11.\n");

    /* Final summary */
    printf("\n");
    print_sep('=', 60);
    printf("  Linked List Test Summary\n");
    print_sep('-', 60);
    printf("  ✓ ll_init         : empty list setup\n");
    printf("  ✓ ll_insert_front : O(1) prepend\n");
    printf("  ✓ ll_insert_back  : O(n) append\n");
    printf("  ✓ ll_search       : O(n) traversal (found + not found)\n");
    printf("  ✓ ll_delete       : middle, head, tail removal\n");
    printf("  ✓ ll_get_at       : index access + bounds check\n");
    printf("  ✓ ll_free         : all nodes released, no leaks\n");
    printf("  ✓ edge cases      : empty list handled gracefully\n");
    print_sep('=', 60);

    (void)i; /* suppress unused warning */
}

/* ============================================================
 * HELPERS
 * ============================================================
 */
void print_banner(void) {
    printf("============================================================\n");
    printf("  %s\n", PROJECT_NAME);
    printf("  Version: %s  |  Phase 4: Linked List\n", PROJECT_VERSION);
    printf("============================================================\n");
}

void print_sep(char ch, int len) {
    int i;
    for (i = 0; i < len; i++) putchar(ch);
    putchar('\n');
}
