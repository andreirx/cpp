/**
 * Detect Cycle in Linked List (Floyd's Algorithm)
 * 
 *
 * =============================================================================
 * UNDER THE HOOD: WHAT IS A CYCLE IN MEMORY?
 * =============================================================================
 *
 * Normal linked list in memory:
 *
 *   [Node A] --next--> [Node B] --next--> [Node C] --next--> NULL
 *   addr 1000          addr 2000          addr 3000
 *
 * Cyclic linked list:
 *
 *   [Node A] --next--> [Node B] --next--> [Node C] --+
 *   addr 1000          addr 2000          addr 3000  |
 *                         ^                          |
 *                         |                          |
 *                         +--------------------------+
 *
 * Node C's 'next' field contains 2000 (address of Node B), not NULL.
 * This creates an infinite loop: A -> B -> C -> B -> C -> B -> ...
 *
 * Why this is bad:
 *   - Traversing the list never terminates
 *   - Counting nodes hangs forever
 *   - Any "walk to end" algorithm fails
 *
 * Why we can't just check for NULL:
 *   - There IS no NULL in a cycle. Following 'next' forever stays in the cycle.
 *   - We need a smarter detection method.
 *
 * =============================================================================
 * CORE INSIGHT: FLOYD'S TORTOISE AND HARE ALGORITHM
 * =============================================================================
 *
 * INTUITION: If two runners are on a circular track, the faster one will
 * eventually "lap" the slower one (catch up from behind).
 *
 * Algorithm:
 *   1. Two pointers: slow (moves 1 step), fast (moves 2 steps)
 *   2. If there's a cycle, fast will eventually meet slow
 *   3. If there's no cycle, fast reaches NULL
 *
 * WHY DOES FAST ALWAYS CATCH SLOW? (Mathematical proof)
 *
 * Once both pointers are in the cycle:
 *   - Let the cycle have length C
 *   - Each iteration, fast gains 1 node on slow (moves 2 vs 1)
 *   - The gap closes by 1 each time
 *   - After at most C iterations, gap becomes 0 (they meet)
 *
 * Detailed analysis:
 *   - Suppose slow is at position p in cycle, fast is at position q
 *   - Gap = (q - p) mod C
 *   - After one iteration: slow at p+1, fast at q+2
 *   - New gap = (q+2 - p-1) mod C = (gap + 1) mod C
 *   - Wait, gap INCREASES? No! Think of it as fast chasing slow.
 *   - If fast is behind slow by gap, after one step fast is behind by (gap-1)
 *   - When gap becomes 0, they collide.
 *
 * Example with cycle of length 4, slow at position 0, fast at position 2:
 *
 *   Initial: slow=0, fast=2, gap=2
 *   Step 1:  slow=1, fast=0 (wraps), gap=1 (fast 1 behind)
 *   Step 2:  slow=2, fast=2, gap=0 -> COLLISION!
 *
 * =============================================================================
 * POINTER MECHANICS: FINDING THE CYCLE START
 * =============================================================================
 *
 * Once we detect a cycle (slow and fast meet), how do we find WHERE it starts?
 *
 * Key insight: Mathematical relationship between meeting point and cycle start.
 *
 * Let:
 *   - F = distance from head to cycle start
 *   - C = cycle length
 *   - M = distance from cycle start to meeting point (along cycle)
 *
 * When slow and fast meet:
 *   - slow traveled: F + M
 *   - fast traveled: F + M + k*C (for some integer k, fast went around k times)
 *   - Since fast travels 2x slow: 2(F + M) = F + M + k*C
 *   - Simplify: F + M = k*C
 *   - Rearrange: F = k*C - M = (k-1)*C + (C - M)
 *
 * What does this mean?
 *   - F = (k-1) complete cycles + (C - M)
 *   - (C - M) is the distance from meeting point to cycle start!
 *
 * Algorithm to find cycle start:
 *   1. Reset slow to head
 *   2. Keep fast at meeting point
 *   3. Move both by 1 step at a time
 *   4. When they meet, that's the cycle start!
 *
 * Why this works:
 *   - slow travels F to reach cycle start
 *   - fast travels (k-1)*C + (C-M) from meeting point
 *   - (k-1)*C just means going around the cycle (ends up same place)
 *   - (C-M) is exactly the remaining distance to cycle start
 *   - They arrive at cycle start at the same time!
 *
 * =============================================================================
 * COMPLEXITY ANALYSIS
 * =============================================================================
 *
 * Time:  O(N) where N is the number of nodes
 *
 *   Case 1 - No cycle:
 *     Fast reaches NULL after N/2 iterations (it moves 2 per iteration).
 *     Each iteration is O(1), so total O(N).
 *
 *   Case 2 - Has cycle:
 *     Phase 1 (detection): At most N + C iterations before collision
 *       - N to get both pointers into the cycle
 *       - C more for fast to catch slow within the cycle
 *     Phase 2 (find start): At most N iterations
 *
 * Space: O(1)
 *   - Only two pointers regardless of list size
 *   - Compare to hash table approach which uses O(N) space
 *
 * =============================================================================
 * WHY NOT USE A HASH TABLE?
 * =============================================================================
 *
 * Alternative approach:
 *   - Store each visited node's address in a hash set
 *   - If we see the same address twice, there's a cycle
 *
 * Hash table approach:
 *   - Time: O(N) - same as Floyd's
 *   - Space: O(N) - must store all visited addresses
 *
 * Floyd's approach:
 *   - Time: O(N) - same
 *   - Space: O(1) - only two pointers!
 *
 * Interview insight: Floyd's algorithm is preferred because it uses O(1) space.
 * If the interviewer asks "can you do it without extra space?", this is the answer.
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

// PHASE 1: Detect if a cycle exists
bool hasCycle(ListNode* head) {
    // Edge cases: empty list or single node without cycle
    if (!head || !head->next) return false;

    // TORTOISE AND HARE: Two pointers starting at head
    ListNode* slow = head;  // Tortoise: moves 1 step per iteration
    ListNode* fast = head;  // Hare: moves 2 steps per iteration
    int step = 0;

    std::cout << "\n=== FLOYD'S TORTOISE AND HARE ===\n";
    std::cout << "Slow moves 1 step, Fast moves 2 steps\n";
    std::cout << "If they meet, there's a cycle\n\n";

    // Loop until fast reaches end (no cycle) or pointers meet (cycle)
    while (fast && fast->next) {
        // MOVE SLOW: One step forward
        slow = slow->next;

        // MOVE FAST: Two steps forward
        // We check fast->next before this, so fast->next->next is safe
        fast = fast->next->next;
        step++;

        std::cout << "Step " << step << ": slow=" << slow->val;
        std::cout << ", fast=" << (fast ? std::to_string(fast->val) : "NULL") << "\n";

        // COLLISION CHECK: If pointers meet, we've found a cycle
        // They point to the SAME NODE (same address), not just same value
        if (slow == fast) {
            std::cout << "  * COLLISION! Cycle detected at node " << slow->val << "\n";
            return true;
        }
    }

    // Fast reached NULL, meaning there's no cycle
    // (In a cycle, you can never reach NULL)
    std::cout << "Fast reached end - no cycle\n";
    return false;
}

// PHASE 2: Find the starting node of the cycle
// Precondition: A cycle is known to exist
ListNode* detectCycleStart(ListNode* head) {
    if (!head || !head->next) return nullptr;

    ListNode* slow = head;
    ListNode* fast = head;

    // PHASE 1: Find meeting point (same as hasCycle)
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) break;  // Found meeting point
    }

    // No cycle case (shouldn't happen if called correctly)
    if (!fast || !fast->next) return nullptr;

    // PHASE 2: Find cycle start
    // Reset slow to head, keep fast at meeting point
    // Move both by 1 step; they'll meet at cycle start
    std::cout << "\n=== FINDING CYCLE START ===\n";
    std::cout << "Reset one pointer to head, move both 1 step\n\n";

    slow = head;  // Reset slow to beginning
    int step = 0;

    // When they meet, both are at the cycle start
    // See mathematical proof in header comments
    while (slow != fast) {
        std::cout << "Step " << ++step << ": slow=" << slow->val << ", fast=" << fast->val << "\n";
        slow = slow->next;  // Move slow by 1
        fast = fast->next;  // Move fast by 1 (not 2!)
    }

    std::cout << "* Cycle starts at node " << slow->val << "\n";
    return slow;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, cyclePos;
    fin >> n >> cyclePos;  // cyclePos: -1 = no cycle, else index where last node connects

    // Create nodes
    std::vector<ListNode*> nodes(n);
    for (int i = 0; i < n; ++i) {
        int val;
        fin >> val;
        nodes[i] = new ListNode(val);
    }

    // Link nodes linearly: 0 -> 1 -> 2 -> ... -> n-1
    for (int i = 0; i < n - 1; ++i) {
        nodes[i]->next = nodes[i + 1];
    }

    // CREATE CYCLE: Last node points back to node at cyclePos
    // This makes the list cyclic: ... -> nodes[n-1] -> nodes[cyclePos] -> ...
    if (cyclePos >= 0 && cyclePos < n) {
        nodes[n - 1]->next = nodes[cyclePos];
    }

    std::cout << "=== DETECT CYCLE IN LINKED LIST ===\n";
    std::cout << "List: ";
    for (int i = 0; i < n; ++i) {
        std::cout << nodes[i]->val;
        if (i < n - 1) std::cout << " -> ";
    }
    if (cyclePos >= 0) {
        std::cout << " -> (back to " << nodes[cyclePos]->val << ")";
    }
    std::cout << "\n";

    bool result = hasCycle(nodes[0]);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Has cycle: " << (result ? "YES" : "NO") << "\n";

    if (result) {
        // Recreate links for finding start (hasCycle may have modified traversal state)
        for (int i = 0; i < n - 1; ++i) {
            nodes[i]->next = nodes[i + 1];
        }
        if (cyclePos >= 0) {
            nodes[n - 1]->next = nodes[cyclePos];
        }
        detectCycleStart(nodes[0]);
    }

    return 0;
}
