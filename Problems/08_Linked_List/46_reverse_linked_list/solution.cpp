/**
 * Reverse Linked List
 * 
 *
 * =============================================================================
 * UNDER THE HOOD: NODE MEMORY LAYOUT
 * =============================================================================
 *
 * A ListNode in memory looks like this (assuming 64-bit architecture):
 *
 *   +-------------------+-------------------+
 *   |       val         |       next        |
 *   |     (4 bytes)     |    (8 bytes)      |
 *   +-------------------+-------------------+
 *   ^                   ^
 *   |                   |
 *   address N           address N+8 (due to alignment)
 *
 * Total size: typically 16 bytes (4 for int + 4 padding + 8 for pointer)
 * The padding exists because pointers must be 8-byte aligned on 64-bit systems.
 *
 * When we have: ListNode* curr = &node;
 *   - curr holds the ADDRESS where the node lives in memory
 *   - curr->val reads 4 bytes at that address
 *   - curr->next reads 8 bytes at address+8, which is ANOTHER ADDRESS
 *
 * Key insight: The 'next' field doesn't contain the next node - it contains
 * the ADDRESS of the next node. This is why pointer manipulation is O(1):
 * we're just changing a number (the address), not moving any data.
 *
 * =============================================================================
 * CORE INSIGHT: WHY REVERSAL IS O(N) TIME, O(1) SPACE
 * =============================================================================
 *
 * Original:    1 → 2 → 3 → 4 → NULL
 *
 * We're not moving nodes in memory. Each node stays exactly where it was
 * allocated. We're only changing the 8-byte 'next' pointer in each node.
 *
 * Before: node1.next = &node2    (points forward)
 * After:  node1.next = NULL      (was the end, now is the start)
 *         node2.next = &node1    (reversed!)
 *
 * The physical memory locations of node1, node2, etc. never change.
 * Only the 'next' pointers (addresses) are rewritten.
 *
 * =============================================================================
 * POINTER MECHANICS: THE THREE-POINTER TECHNIQUE
 * =============================================================================
 *
 * Why three pointers (prev, curr, next)?
 *
 *   prev     curr     next
 *    |        |        |
 *    v        v        v
 *   NULL     [1] ---> [2] ---> [3] ---> NULL
 *
 * Problem: If we do curr->next = prev (reverse the link), we LOSE access
 * to the rest of the list! The arrow from [1] to [2] is our only path forward.
 *
 * Solution: Save curr->next in 'next' BEFORE breaking the link.
 *
 * Step-by-step for reversing 1 → 2 → 3:
 *
 *   Initial:  prev=NULL, curr=1, list: 1→2→3→NULL
 *
 *   Step 1:   next = curr->next     // Save: next=2
 *             curr->next = prev     // Reverse: 1→NULL
 *             prev = curr           // Advance: prev=1
 *             curr = next           // Advance: curr=2
 *             State: NULL←1  2→3→NULL
 *
 *   Step 2:   next = curr->next     // Save: next=3
 *             curr->next = prev     // Reverse: 2→1
 *             prev = curr           // Advance: prev=2
 *             curr = next           // Advance: curr=3
 *             State: NULL←1←2  3→NULL
 *
 *   Step 3:   next = curr->next     // Save: next=NULL
 *             curr->next = prev     // Reverse: 3→2
 *             prev = curr           // Advance: prev=3
 *             curr = next           // Advance: curr=NULL (exit loop)
 *             State: NULL←1←2←3  (prev points to new head)
 *
 * =============================================================================
 * COMPLEXITY ANALYSIS
 * =============================================================================
 *
 * ITERATIVE:
 *   Time:  O(N) - visit each node exactly once
 *   Space: O(1) - only three pointers regardless of list size
 *
 * RECURSIVE:
 *   Time:  O(N) - one function call per node
 *   Space: O(N) - call stack holds N frames (each ~16-32 bytes for return
 *                 address + saved registers + local variables)
 *
 * Interview insight: Iterative is preferred for production code because
 * the recursive version can stack overflow on lists with 100K+ nodes.
 * The call stack typically has a limit of 1-8 MB.
 *
 * =============================================================================
 * WHY STD::LIST USES DOUBLY-LINKED (NOT SINGLY-LINKED)
 * =============================================================================
 *
 * std::list is doubly-linked because:
 *   1. O(1) removal at any position (given an iterator)
 *   2. O(1) insertion before any position
 *   3. Bidirectional iteration (can go backwards)
 *
 * Singly-linked lists (like this problem) require O(N) to find the previous
 * node, making deletion O(N) even if you have a pointer to the node.
 *
 * Trade-off: Doubly-linked uses 2x pointer space (16 bytes vs 8 bytes per node).
 *
 * =============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

void printList(ListNode* head, const std::string& label = "") {
    if (!label.empty()) std::cout << label;
    std::cout << "[";
    while (head) {
        std::cout << head->val;
        if (head->next) std::cout << " -> ";
        head = head->next;
    }
    std::cout << "]\n";
}

// ===== ITERATIVE APPROACH =====
ListNode* reverseIterative(ListNode* head) {
    // prev: the node that should come AFTER curr in the reversed list
    // Initially NULL because the first node becomes the last (points to nothing)
    ListNode* prev = nullptr;

    // curr: the node we're currently processing
    ListNode* curr = head;
    int step = 0;

    std::cout << "\n=== ITERATIVE REVERSAL ===\n";
    std::cout << "Three pointers: prev, curr, next\n\n";

    while (curr) {
        // CRITICAL: Save next pointer BEFORE we overwrite curr->next
        // Without this, we'd lose access to the rest of the list
        ListNode* nextTemp = curr->next;

        std::cout << "Step " << ++step << ":\n";
        std::cout << "  prev=" << (prev ? std::to_string(prev->val) : "NULL");
        std::cout << ", curr=" << curr->val;
        std::cout << ", next=" << (nextTemp ? std::to_string(nextTemp->val) : "NULL") << "\n";

        // REVERSE THE LINK: This single line is the core operation
        // We're writing a new address into curr's 'next' field
        // Before: curr->next points to nextTemp (forward)
        // After:  curr->next points to prev (backward)
        curr->next = prev;
        std::cout << "  Reversed: " << curr->val << " -> " << (prev ? std::to_string(prev->val) : "NULL") << "\n";

        // ADVANCE POINTERS: Move our "window" forward
        // prev becomes curr (we just processed it)
        prev = curr;
        // curr becomes next (move to the next unprocessed node)
        curr = nextTemp;

        // Show current state
        std::cout << "  Reversed so far: ";
        printList(prev);
        std::cout << "\n";
    }

    // When loop ends, curr is NULL and prev points to the last node processed
    // which is the new head of the reversed list
    return prev;
}

// ===== RECURSIVE APPROACH =====
// The recursive approach works by:
// 1. Recursing to the end of the list
// 2. On the way back (unwinding), reversing each link
ListNode* reverseRecursive(ListNode* head, int depth = 0) {
    std::string indent(depth * 2, ' ');

    // BASE CASE: Empty list or single node
    // A list of 0 or 1 nodes is already "reversed"
    if (!head || !head->next) {
        std::cout << indent << "Base case: node " << (head ? std::to_string(head->val) : "NULL") << "\n";
        return head;  // This becomes the new head of the entire reversed list
    }

    // RECURSIVE CASE: First, reverse everything after this node
    std::cout << indent << "Recurse on " << head->val << " -> " << head->next->val << "\n";
    ListNode* newHead = reverseRecursive(head->next, depth + 1);

    // BACKTRACK PHASE: Now reverse the link between head and head->next
    // At this point, head->next's portion is already reversed
    //
    // Before: head -> head->next -> (reversed portion)
    // We need: head <- head->next <- (reversed portion)
    //
    // head->next still points to what was the next node
    // That node's 'next' should now point back to head
    std::cout << indent << "Backtrack: make " << head->next->val << " -> " << head->val << "\n";
    head->next->next = head;  // Make the next node point back to us
    head->next = nullptr;     // We're now the end, so point to NULL

    // newHead propagates unchanged through all recursive returns
    // It's always the last node of the original list (first of reversed)
    return newHead;
}

// Helper: Create a linked list from a vector
// Uses the DUMMY NODE technique (explained in problem 47)
ListNode* createList(std::vector<int>& nums) {
    ListNode dummy(0);        // Stack-allocated dummy, don't need to free
    ListNode* tail = &dummy;  // tail tracks where to append
    for (int n : nums) {
        tail->next = new ListNode(n);  // Append new node
        tail = tail->next;              // Move tail forward
    }
    return dummy.next;  // dummy.next is the real head
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> arr(n);
    for (int i = 0; i < n; ++i) fin >> arr[i];

    std::cout << "=== REVERSE LINKED LIST ===\n";
    std::cout << "Original: ";
    ListNode* list1 = createList(arr);
    printList(list1);

    // Iterative
    ListNode* reversed1 = reverseIterative(list1);
    std::cout << "After iterative: ";
    printList(reversed1);

    // Recreate list for recursive
    std::cout << "\n=== RECURSIVE REVERSAL ===\n";
    ListNode* list2 = createList(arr);
    std::cout << "Original: ";
    printList(list2);
    std::cout << "\n";

    ListNode* reversed2 = reverseRecursive(list2);
    std::cout << "\nAfter recursive: ";
    printList(reversed2);

    return 0;
}
