/**
 * Middle Stack - Custom Data Structure
 * 
 *
 * Operations: push, pop, pushMiddle, popMiddle - all O(1)
 *
 * ============================================================================
 * UNDER THE HOOD: std::deque Memory Layout
 * ============================================================================
 *
 * Unlike std::stack (which wraps deque for LIFO only), we use raw std::deque
 * because we need access to BOTH ends.
 *
 * std::deque memory layout:
 *
 *   std::deque<int> left, right;
 *
 *   Deque object:
 *   +------------------+
 *   | map pointer      |----> [ptr0][ptr1][ptr2][ptr3]  (block pointer array)
 *   | map size         |          |      |      |
 *   | start iterator   |          v      v      v
 *   | finish iterator  |       [blk0] [blk1] [blk2]     (fixed-size blocks)
 *   +------------------+       [1,2,3] [4,5,6] [7,8,9]
 *
 * Why deque allows O(1) at both ends:
 *   - Blocks are fixed-size arrays (~512 bytes / sizeof(T))
 *   - Map is array of block pointers, can grow at EITHER end
 *   - push_front: If room in first block, insert. Else allocate new block.
 *   - push_back: If room in last block, insert. Else allocate new block.
 *   - No element copying needed (unlike vector reallocation)
 *
 * Operations used:
 *   push_front(), push_back(), pop_front(), pop_back() - all O(1)
 *   front(), back() - O(1) access to ends
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Standard stack gives O(1) push/pop at TOP only.
 * We need O(1) access to MIDDLE.
 *
 * Key insight: Split storage into TWO halves that meet at the middle.
 *
 *   Logical stack:  [1, 2, 3, 4, 5, 6, 7]
 *                        ^middle
 *
 *   Implementation:
 *     left  = [1, 2, 3]     (first half, growing rightward)
 *     right = [4, 5, 6, 7]  (second half including middle, growing rightward)
 *
 *   Middle element = right.front() = 4
 *   Top element = right.back() = 7
 *
 * By maintaining a size invariant, we always know where the middle is.
 *
 * ============================================================================
 * TWO-DEQUE INVARIANT
 * ============================================================================
 *
 * INVARIANT: right.size() == left.size() OR right.size() == left.size() + 1
 *
 * In other words: |right| - |left| is always 0 or 1.
 *
 * Why this invariant?
 *   - Middle element is ALWAYS right.front()
 *   - If odd total size: right has the extra (middle) element
 *   - If even total size: right.front() is the "upper middle"
 *
 * Visual with invariant:
 *   Size 5: left=[a,b], right=[c,d,e]    |right|=3, |left|=2, diff=1
 *   Size 6: left=[a,b,c], right=[d,e,f]  |right|=3, |left|=3, diff=0
 *   Size 7: left=[a,b,c], right=[d,e,f,g] |right|=4, |left|=3, diff=1
 *
 * Balance operation restores invariant after any modification:
 *   if |right| > |left| + 1:  Move right.front() to left.back()
 *   if |left| > |right|:      Move left.back() to right.front()
 *
 * ============================================================================
 * OPERATIONS EXPLAINED
 * ============================================================================
 *
 * push(x):
 *   1. Add x to right.back() (new top of stack)
 *   2. Balance: If right too big, shift one element to left
 *
 * pop():
 *   1. Remove from right.back() (remove top)
 *   2. Balance: If left too big, shift one element to right
 *
 * pushMiddle(x):
 *   1. Add x to left.back() (just before current middle)
 *   2. Balance: x might become the new middle if sizes need adjustment
 *
 * popMiddle():
 *   1. Remove right.front() (the middle element)
 *   2. Balance: Restore invariant
 *
 * All operations: 1 deque operation + 1 balance = O(1)
 *
 * ============================================================================
 * WHY O(1) FOR ALL OPERATIONS?
 * ============================================================================
 *
 * Each operation involves:
 *   1. One deque push/pop: O(1)
 *   2. Balance: At most ONE element transfer between deques: O(1)
 *
 * Deque front/back operations are O(1) by design.
 * Balance transfers at most one element.
 * No loops, no iteration over elements.
 *
 * Contrast with single-deque approach:
 *   - pushMiddle would require shifting n/2 elements: O(n)
 *   - Two-deque design avoids this by keeping middle at deque boundary
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time (all operations): O(1)
 *   - push:       O(1) deque push_back + O(1) balance
 *   - pop:        O(1) deque pop_back + O(1) balance
 *   - pushMiddle: O(1) deque push_back + O(1) balance
 *   - popMiddle:  O(1) deque pop_front + O(1) balance
 *
 * Space: O(n) where n = number of elements in stack
 *   - left.size() + right.size() = n
 *   - No auxiliary storage beyond the two deques
 */

#include <iostream>
#include <fstream>
#include <deque>
#include <string>

class MiddleStack {
private:
    std::deque<int> left;   // First half: elements before middle
    std::deque<int> right;  // Second half: middle element + elements after
    // INVARIANT: right.size() == left.size() OR right.size() == left.size() + 1

    void balance() {
        // Restore invariant after any modification
        //
        // Case 1: right has too many elements (diff > 1)
        // Move the front of right to back of left
        if (right.size() > left.size() + 1) {
            left.push_back(right.front());   // O(1)
            right.pop_front();                // O(1)
        }
        // Case 2: left has too many elements (diff < 0)
        // Move the back of left to front of right
        else if (left.size() > right.size()) {
            right.push_front(left.back());   // O(1)
            left.pop_back();                  // O(1)
        }
        // Case 3: Invariant already satisfied (diff = 0 or 1)
        // No action needed
    }

public:
    void printState(const std::string& op) {
        std::cout << "  After " << op << ":\n";
        std::cout << "    Left:  [";
        for (size_t i = 0; i < left.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << left[i];
        }
        std::cout << "]\n";
        std::cout << "    Right: [";
        for (size_t i = 0; i < right.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << right[i];
        }
        std::cout << "]\n";

        // Show logical stack view with middle highlighted
        std::cout << "    Stack (bottom->top): [";
        for (size_t i = 0; i < left.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << left[i];
        }
        for (size_t i = 0; i < right.size(); ++i) {
            if (left.size() > 0 || i > 0) std::cout << ", ";
            if (i == 0 && !right.empty()) {
                std::cout << ">" << right[i] << "<";  // Mark middle
            } else {
                std::cout << right[i];
            }
        }
        std::cout << "]  (>x< = middle)\n\n";
    }

    void push(int x) {
        std::cout << "push(" << x << ")\n";
        // New element goes to top of stack = back of right deque
        right.push_back(x);
        // Rebalance: right may now be too large
        balance();
        printState("push");
    }

    int pop() {
        if (right.empty()) {
            std::cout << "pop() -> Stack empty!\n\n";
            return -1;
        }
        // Top of stack = back of right deque
        int val = right.back();
        right.pop_back();
        // Rebalance: left may now be larger than right
        balance();
        std::cout << "pop() -> " << val << "\n";
        printState("pop");
        return val;
    }

    void pushMiddle(int x) {
        std::cout << "pushMiddle(" << x << ")\n";
        // Insert just before current middle
        // Current middle is right.front()
        // After insertion, x should be the new middle (or just before it)
        // Strategy: Add to left.back(), then balance will adjust
        left.push_back(x);
        // Rebalance: Invariant may be violated
        balance();
        printState("pushMiddle");
    }

    int popMiddle() {
        if (right.empty()) {
            std::cout << "popMiddle() -> Stack empty!\n\n";
            return -1;
        }
        // Middle is always right.front() by our invariant
        int val = right.front();
        right.pop_front();
        // Rebalance: left may now be larger than right
        balance();
        std::cout << "popMiddle() -> " << val << "\n";
        printState("popMiddle");
        return val;
    }

    int peekMiddle() {
        if (right.empty()) return -1;
        // Middle is always at right.front()
        return right.front();
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== MIDDLE STACK ===\n";
    std::cout << "Operations: push, pop, pushMiddle, popMiddle - all O(1)\n";
    std::cout << "Implementation: Two deques (left, right)\n";
    std::cout << "Invariant: right.size() == left.size() OR right.size() == left.size() + 1\n\n";

    MiddleStack stack;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "push") {
            int x; fin >> x;
            stack.push(x);
        } else if (op == "pop") {
            stack.pop();
        } else if (op == "pushMiddle") {
            int x; fin >> x;
            stack.pushMiddle(x);
        } else if (op == "popMiddle") {
            stack.popMiddle();
        }
    }

    std::cout << "=== OPERATIONS COMPLETE ===\n";
    return 0;
}
