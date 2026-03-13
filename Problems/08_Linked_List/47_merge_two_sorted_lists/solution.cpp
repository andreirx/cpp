/**
 * Merge Two Sorted Lists
 * 
 *
 * =============================================================================
 * UNDER THE HOOD: POINTER REASSIGNMENT VS DATA COPYING
 * =============================================================================
 *
 * When merging linked lists, we have two choices:
 *
 * APPROACH 1 - Copy data (BAD):
 *   - Create new nodes, copy values from source lists
 *   - Time: O(N+M), Space: O(N+M) for new nodes
 *   - Memory allocations are SLOW (malloc/new is expensive)
 *
 * APPROACH 2 - Rewire pointers (GOOD, what we do here):
 *   - Reuse existing nodes, just change their 'next' pointers
 *   - Time: O(N+M), Space: O(1)
 *   - No allocations, just writing 8-byte addresses
 *
 * Under the hood, tail->next = l1 compiles to something like:
 *   MOV [tail + 8], l1    // Write l1's address to tail's next field
 *
 * This is a single CPU instruction, ~1 nanosecond.
 * Compare to malloc which can take 100+ nanoseconds.
 *
 * =============================================================================
 * CORE INSIGHT: THE DUMMY NODE TECHNIQUE
 * =============================================================================
 *
 * Problem: The merged list needs a "head", but we don't know which node
 * it will be until we compare l1->val and l2->val.
 *
 * Without dummy node (UGLY):
 *
 *   ListNode* head = nullptr;
 *   ListNode* tail = nullptr;
 *
 *   if (l1->val <= l2->val) {
 *       head = l1;
 *       tail = l1;
 *       l1 = l1->next;
 *   } else {
 *       head = l2;
 *       tail = l2;
 *       l2 = l2->next;
 *   }
 *   // Now continue with the merge loop...
 *
 * This duplicates the comparison logic! And we need special cases for
 * when l1 or l2 is initially empty.
 *
 * With dummy node (ELEGANT):
 *
 *   ListNode dummy(0);       // Fake node, val doesn't matter
 *   ListNode* tail = &dummy; // tail starts at dummy
 *
 *   // Now the merge loop can just do:
 *   tail->next = (smaller node);
 *   tail = tail->next;
 *
 *   return dummy.next;  // The real head is what dummy points to
 *
 * Why this works:
 *   - dummy is on the STACK (automatic storage), costs nothing
 *   - We never dereference dummy.val, it's just a placeholder
 *   - tail->next = x works uniformly, whether tail is dummy or a real node
 *   - dummy.next automatically becomes the head after first assignment
 *
 * MEMORY LAYOUT:
 *
 *   Stack:                    Heap:
 *   +-----------+             +-----+     +-----+     +-----+
 *   |  dummy    |---next---->| l1a |---->| l1b |---->| ... |
 *   |  (0, ?)   |             +-----+     +-----+     +-----+
 *   +-----------+
 *
 * After merge, dummy.next points to whichever node came first.
 *
 * =============================================================================
 * POINTER MECHANICS: THE MERGE PROCESS
 * =============================================================================
 *
 * Given: l1 = [1, 3, 5], l2 = [2, 4, 6]
 *
 * Initial state:
 *   dummy -> NULL
 *   tail = &dummy
 *   l1 -> [1] -> [3] -> [5] -> NULL
 *   l2 -> [2] -> [4] -> [6] -> NULL
 *
 * Step 1: 1 < 2, take from l1
 *   tail->next = l1      // dummy.next = [1]
 *   l1 = l1->next        // l1 now points to [3]
 *   tail = tail->next    // tail now points to [1]
 *
 *   dummy -> [1]
 *            tail, l1 was here
 *
 * Step 2: 3 > 2, take from l2
 *   tail->next = l2      // [1].next = [2]
 *   l2 = l2->next        // l2 now points to [4]
 *   tail = tail->next    // tail now points to [2]
 *
 *   dummy -> [1] -> [2]
 *                   tail
 *
 * And so on...
 *
 * KEY INSIGHT: We're not creating new nodes or copying data.
 * We're just making existing nodes point to each other in sorted order.
 *
 * =============================================================================
 * COMPLEXITY ANALYSIS
 * =============================================================================
 *
 * Time:  O(N + M) where N, M are lengths of the two lists
 *        - Each node is visited exactly once
 *        - Each visit does O(1) work (one comparison, one pointer write)
 *
 * Space: O(1)
 *        - Only a fixed number of pointers (dummy, tail, l1, l2)
 *        - Stack-allocated dummy doesn't count as "extra" in interview terms
 *
 * Interview tip: This is optimal. You can't merge two sorted lists
 * in less than O(N+M) time because you must examine every element
 * to know where it belongs.
 *
 * =============================================================================
 * WHY "ATTACH REMAINING" WORKS
 * =============================================================================
 *
 * When one list is exhausted, we just do: tail->next = l1 (or l2)
 *
 * We don't need a loop to attach remaining nodes one by one because:
 *   - The remaining nodes are already linked together
 *   - They're already sorted (we only took from sorted lists)
 *   - A single pointer assignment chains the entire remainder
 *
 * This is O(1), not O(remaining length). The remaining nodes aren't
 * "copied" - they just become part of our result list by virtue of
 * tail->next pointing to their head.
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

ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    // DUMMY NODE: Stack-allocated placeholder
    // Its value (0) is never used; it just gives us a starting point
    // for tail->next operations
    ListNode dummy(0);

    // tail: always points to the LAST node of our merged list so far
    // Initially points to dummy, which will be "before" the real head
    ListNode* tail = &dummy;
    int step = 0;

    std::cout << "\n=== MERGE ALGORITHM ===\n";
    std::cout << "Use dummy head, compare and link smaller value\n\n";

    // MAIN MERGE LOOP: Continue while both lists have nodes
    while (l1 && l2) {
        std::cout << "Step " << ++step << ":\n";
        std::cout << "  l1 points to: " << l1->val << "\n";
        std::cout << "  l2 points to: " << l2->val << "\n";

        if (l1->val <= l2->val) {
            std::cout << "  " << l1->val << " <= " << l2->val << " -> take from l1\n";

            // POINTER REASSIGNMENT: Make tail point to l1
            // This "steals" the node from l1's list into our merged list
            // The node doesn't move in memory; only the 'next' pointer changes
            tail->next = l1;

            // Advance l1 to its next node (we've "consumed" the current one)
            l1 = l1->next;
        } else {
            std::cout << "  " << l1->val << " > " << l2->val << " -> take from l2\n";

            // Same logic, but taking from l2
            tail->next = l2;
            l2 = l2->next;
        }

        // Advance tail to the node we just added
        // tail must always point to the end so we can append more
        tail = tail->next;

        printList(dummy.next, "  Merged so far: ");
        std::cout << "\n";
    }

    // ATTACH REMAINING: One list is exhausted, attach the other's remainder
    // This is O(1), not O(remaining length)!
    // We're just making tail->next point to the head of the remaining sublist
    if (l1) {
        std::cout << "l2 exhausted, attach remaining l1\n";
        tail->next = l1;  // Entire remaining l1 list is now part of result
    }
    if (l2) {
        std::cout << "l1 exhausted, attach remaining l2\n";
        tail->next = l2;  // Entire remaining l2 list is now part of result
    }

    // RETURN: dummy.next is the real head
    // dummy itself was just a placeholder to simplify our code
    return dummy.next;
}

// Helper: Create a linked list from a vector using dummy node technique
ListNode* createList(std::vector<int>& nums) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int n : nums) {
        tail->next = new ListNode(n);
        tail = tail->next;
    }
    return dummy.next;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n1, n2;
    fin >> n1;
    std::vector<int> arr1(n1);
    for (int i = 0; i < n1; ++i) fin >> arr1[i];

    fin >> n2;
    std::vector<int> arr2(n2);
    for (int i = 0; i < n2; ++i) fin >> arr2[i];

    ListNode* l1 = createList(arr1);
    ListNode* l2 = createList(arr2);

    std::cout << "=== MERGE TWO SORTED LISTS ===\n";
    printList(l1, "List 1: ");
    printList(l2, "List 2: ");

    ListNode* merged = mergeTwoLists(l1, l2);

    std::cout << "\n=== RESULT ===\n";
    printList(merged, "Merged: ");

    return 0;
}
