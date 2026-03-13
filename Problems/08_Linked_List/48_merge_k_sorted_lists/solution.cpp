/**
 * Merge K Sorted Lists
 * 
 *
 * =============================================================================
 * UNDER THE HOOD: MIN-HEAP IMPLEMENTATION
 * =============================================================================
 *
 * std::priority_queue is implemented as a BINARY HEAP stored in a std::vector.
 *
 * Binary heap properties:
 *   - Complete binary tree stored in array form
 *   - Parent at index i has children at 2i+1 and 2i+2
 *   - Child at index i has parent at (i-1)/2
 *   - Heap property: parent >= children (max-heap) or parent <= children (min-heap)
 *
 * Memory layout for heap of 5 elements [1, 3, 2, 7, 5] (min-heap view):
 *
 *   Vector: [1] [3] [2] [7] [5]
 *   Index:   0   1   2   3   4
 *
 *   Tree view:        1          <- index 0
 *                   /   \
 *                  3     2       <- indices 1, 2
 *                 / \
 *                7   5           <- indices 3, 4
 *
 * Why O(log K) for push/pop:
 *   - push: Add at end, "bubble up" by swapping with parent until heap property restored
 *   - pop:  Remove root, move last element to root, "bubble down" until heap property restored
 *   - Tree height is log2(K), so at most log2(K) swaps
 *
 * IMPORTANT: std::priority_queue is a MAX-heap by default!
 * We need a MIN-heap, so we provide a custom comparator that reverses the comparison.
 *
 * Comparator semantics (confusing!):
 *   - Return true if 'a' should have LOWER priority than 'b'
 *   - For min-heap: return a->val > b->val (larger values have lower priority)
 *
 * =============================================================================
 * CORE INSIGHT: WHY MIN-HEAP GIVES O(N LOG K)
 * =============================================================================
 *
 * NAIVE APPROACH - O(NK):
 *   - Repeatedly scan all K list heads to find minimum
 *   - Each of N elements requires scanning K heads = O(NK)
 *
 * HEAP APPROACH - O(N log K):
 *   - Heap always contains at most K elements (one head from each non-empty list)
 *   - Finding minimum: O(1) - just peek at heap top
 *   - Removing minimum and adding next: O(log K) - heap operations
 *   - Total: N elements * O(log K) per element = O(N log K)
 *
 * For K=1000 lists with N=1,000,000 total elements:
 *   - Naive: 1,000,000 * 1,000 = 10^9 operations
 *   - Heap:  1,000,000 * log2(1000) = 1,000,000 * 10 = 10^7 operations
 *   - That's 100x faster!
 *
 * =============================================================================
 * POINTER MECHANICS: WHAT'S IN THE HEAP
 * =============================================================================
 *
 * The heap stores POINTERS to ListNode, not the nodes themselves.
 *
 * Why pointers?
 *   1. Nodes are already allocated on heap (via new), can't move them
 *   2. Comparing pointers is fast (compare their ->val fields)
 *   3. After extracting a node, we can follow its ->next to get the successor
 *
 * Heap state example (3 lists):
 *
 *   List 0: [1] -> [4] -> [7]
 *   List 1: [2] -> [5] -> [8]
 *   List 2: [3] -> [6] -> [9]
 *
 *   Initial heap (stores pointers to heads):
 *   [ ptr_to_1, ptr_to_2, ptr_to_3 ]  (organized as min-heap)
 *
 *   After extracting 1 and pushing 4:
 *   [ ptr_to_2, ptr_to_4, ptr_to_3 ]  (2 is now min)
 *
 * The heap reorganizes itself after each push/pop to maintain the min-heap property.
 *
 * =============================================================================
 * COMPLEXITY ANALYSIS
 * =============================================================================
 *
 * Time:  O(N log K)
 *        - N = total number of nodes across all lists
 *        - K = number of lists
 *        - Each node is pushed and popped exactly once: O(log K) per node
 *
 * Space: O(K)
 *        - Heap contains at most K elements at any time
 *        - Plus O(1) for tail pointer and dummy node
 *
 * Interview insight: This is optimal. You can't do better than O(N log K).
 * Proof sketch: Each of N elements must be examined (O(N) minimum), and
 * determining the next minimum from K candidates requires O(log K) with
 * comparison-based methods.
 *
 * =============================================================================
 * ALTERNATIVE APPROACHES (KNOW THESE FOR INTERVIEW)
 * =============================================================================
 *
 * 1. DIVIDE AND CONQUER - O(N log K)
 *    - Merge lists pairwise: K lists -> K/2 lists -> K/4 lists -> ... -> 1 list
 *    - log K rounds, each round processes N elements total
 *    - Same complexity as heap, but different constant factors
 *
 * 2. MERGE ONE BY ONE - O(NK)
 *    - Merge list[0] with list[1], result with list[2], etc.
 *    - After merging i lists, result has ~i*N/K nodes
 *    - Total: sum(i * N/K) for i=1 to K = O(NK)
 *
 * Heap approach is often preferred because:
 *   - Easy to implement correctly
 *   - Streaming-friendly (can start outputting results immediately)
 *   - Good cache behavior (heap fits in cache for reasonable K)
 *
 * =============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// COMPARATOR FOR MIN-HEAP
// priority_queue is max-heap by default, so we reverse the comparison
// Return true if 'a' should be "below" 'b' in the heap (lower priority)
// For min-heap: larger values should be below smaller values
struct Compare {
    bool operator()(ListNode* a, ListNode* b) {
        return a->val > b->val;  // Returns true if a is LARGER, pushing it down
    }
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

// Debug helper: print heap contents (by copying, since pq doesn't allow iteration)
void printHeap(std::priority_queue<ListNode*, std::vector<ListNode*>, Compare> pq) {
    std::cout << "  Heap values: [";
    std::vector<ListNode*> temp;
    while (!pq.empty()) {
        temp.push_back(pq.top());
        pq.pop();
    }
    for (size_t i = 0; i < temp.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << temp[i]->val;
    }
    std::cout << "] (min at front)\n";
}

ListNode* mergeKLists(std::vector<ListNode*>& lists) {
    // MIN-HEAP: Stores pointers to the current head of each non-empty list
    // Template args: element type, underlying container, comparator
    std::priority_queue<ListNode*, std::vector<ListNode*>, Compare> minHeap;

    std::cout << "\n=== MIN-HEAP MERGE ALGORITHM ===\n";
    std::cout << "1. Add all list heads to min-heap\n";
    std::cout << "2. Pop min, add to result, push its next\n";
    std::cout << "3. Repeat until heap empty\n\n";

    // INITIALIZATION: Add all non-null heads to the heap
    // This takes O(K log K) time, but is dominated by the main loop
    std::cout << "Initializing heap with list heads:\n";
    for (size_t i = 0; i < lists.size(); ++i) {
        if (lists[i]) {
            minHeap.push(lists[i]);
            std::cout << "  Added head of list " << i << ": " << lists[i]->val << "\n";
        }
    }
    printHeap(minHeap);
    std::cout << "\n";

    // DUMMY NODE: Same technique as merge-two-lists
    // Simplifies edge cases and avoids special-casing the first node
    ListNode dummy(0);
    ListNode* tail = &dummy;
    int step = 0;

    // MAIN LOOP: Extract min, append to result, push successor
    while (!minHeap.empty()) {
        // EXTRACT MIN: O(log K)
        // top() returns the smallest element (due to our comparator)
        ListNode* node = minHeap.top();
        minHeap.pop();

        std::cout << "Step " << ++step << ": Extract min = " << node->val << "\n";

        // APPEND TO RESULT: O(1)
        // We're reusing the existing node, just changing who points to it
        tail->next = node;
        tail = tail->next;

        // PUSH SUCCESSOR: O(log K)
        // If this node has a next, that becomes the new head of its list
        // Add it to the heap so it competes for next minimum
        if (node->next) {
            std::cout << "  Push next value: " << node->next->val << "\n";
            minHeap.push(node->next);
        }

        if (!minHeap.empty()) {
            printHeap(minHeap);
        }

        printList(dummy.next, "  Result so far: ");
        std::cout << "\n";
    }

    // Return the real head (dummy.next, not dummy itself)
    return dummy.next;
}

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
    int k;
    fin >> k;

    std::vector<ListNode*> lists;

    std::cout << "=== MERGE K SORTED LISTS ===\n";
    std::cout << "Number of lists: " << k << "\n\n";

    for (int i = 0; i < k; ++i) {
        int n;
        fin >> n;
        std::vector<int> arr(n);
        for (int j = 0; j < n; ++j) fin >> arr[j];

        ListNode* list = createList(arr);
        lists.push_back(list);

        std::cout << "List " << i << ": ";
        printList(list);
    }

    ListNode* merged = mergeKLists(lists);

    std::cout << "=== RESULT ===\n";
    printList(merged, "Merged list: ");

    return 0;
}
