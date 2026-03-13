/*******************************************************************************
 * PROBLEM 71: Dinner Plate Stacks
 *
 * CORE INSIGHT:
 * Multiple fixed-capacity stacks where push() goes to the LEFTMOST non-full
 * stack and pop() comes from the RIGHTMOST non-empty stack. Use a MIN-HEAP
 * to efficiently track which stack indices have available space.
 *
 * THE DATA STRUCTURE:
 * 1. vector<stack<int>> stacks: The actual stacks
 * 2. priority_queue<int, ..., greater<int>> available: Min-heap of non-full stack indices
 *
 * THE LEFTMOST TRACKING PROBLEM:
 * After popAtStack(i), stack i has space but may not be leftmost.
 * Naive approach: Linear scan for leftmost non-full = O(n) push
 * Solution: Min-heap gives smallest (leftmost) index with space = O(log n) push
 *
 * UNDER THE HOOD - Min-Heap for Leftmost:
 *
 * The min-heap (priority_queue with greater<int>) keeps the SMALLEST index
 * with available space at the top. This is exactly the "leftmost" stack.
 *
 * Example: Stacks with capacity 2
 *   push(1): Stack 0 has space, push there. [1]
 *   push(2): Stack 0 has space, push there. [1,2] (now full)
 *   push(3): Stack 0 full, create stack 1, push there. [1,2], [3]
 *   popAtStack(0): Pop from stack 0. [2], [3]. Index 0 added to heap.
 *   push(4): Heap says index 0 has space, push there. [2,4], [3]
 *
 * STALE ENTRIES IN THE HEAP:
 * Problem: When a stack becomes full, its index may still be in the heap.
 * Solution: Lazy deletion - when we pop from heap, verify the stack has space.
 *   If not, discard and pop again.
 *
 * Also need to handle:
 * - Index beyond current stacks.size() (stack was removed)
 * - Stack at index is actually full (we pushed to it)
 *
 * POP FROM RIGHTMOST:
 * pop() must return from the rightmost non-empty stack.
 * Strategy: Check stacks.back(). If empty, pop_back() the entire stack.
 * Repeat until we find a non-empty stack or all stacks are gone.
 *
 * WHY MIN-HEAP WORKS:
 * - Push: O(log n) to get leftmost from heap
 * - popAtStack: O(log n) to add index to heap
 * - pop: O(1) to access rightmost, plus O(k) to clean trailing empties
 *
 * Without heap:
 * - Push would need O(n) scan to find leftmost non-full
 * - This breaks O(log n) requirement
 *
 * COMPLEXITY:
 * - push(val): O(log n) for heap operations
 * - pop(): O(log n) amortized (trailing cleanup is amortized)
 * - popAtStack(index): O(log n) for adding to heap
 * - Space: O(total elements) for stacks + O(n) for heap
 *
 * EDGE CASES:
 * - pop() on empty system: return -1
 * - popAtStack(i) where i doesn't exist or is empty: return -1
 * - push() when all stacks full: create new stack
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <functional>

class DinnerPlates {
    int capacity;
    std::vector<std::stack<int>> stacks;
    // Min-heap: indices of stacks that are not full
    // Smallest index (leftmost) is at top
    std::priority_queue<int, std::vector<int>, std::greater<int>> available;

public:
    DinnerPlates(int cap) : capacity(cap) {
        std::cout << "Created DinnerPlates with capacity " << cap << "\n\n";
    }

    void push(int val) {
        std::cout << "PUSH(" << val << ")\n";

        // Clean stale entries from heap
        // Stale = index beyond current size, or stack at index is full
        while (!available.empty()) {
            int idx = available.top();
            if (idx < (int)stacks.size() && (int)stacks[idx].size() < capacity) {
                break;  // Valid entry found
            }
            if (idx > (int)stacks.size()) {
                break;  // Will need new stack anyway
            }
            std::cout << "  Removing stale index " << idx << " from heap\n";
            available.pop();
        }

        int targetIdx;
        if (available.empty() || available.top() >= (int)stacks.size()) {
            // Need new stack (no existing stack has space)
            targetIdx = stacks.size();
            stacks.push_back(std::stack<int>());
            std::cout << "  Created new stack at index " << targetIdx << "\n";
        } else {
            // Use leftmost available stack (min-heap top)
            targetIdx = available.top();
            std::cout << "  Using existing stack at index " << targetIdx << "\n";
        }

        stacks[targetIdx].push(val);
        std::cout << "  Pushed " << val << " to stack " << targetIdx << "\n";

        // Update heap based on new stack state
        if ((int)stacks[targetIdx].size() == capacity) {
            // Stack is now full, remove from available if it's the top
            if (!available.empty() && available.top() == targetIdx) {
                available.pop();
                std::cout << "  Stack " << targetIdx << " now full, removed from available\n";
            }
        } else if (available.empty() || available.top() != targetIdx) {
            // Stack still has space and not tracked, add to heap
            available.push(targetIdx);
        }

        printState();
    }

    int pop() {
        std::cout << "POP()\n";

        // Remove trailing empty stacks
        // These can accumulate from popAtStack operations
        while (!stacks.empty() && stacks.back().empty()) {
            std::cout << "  Removing trailing empty stack " << (stacks.size() - 1) << "\n";
            stacks.pop_back();
        }

        if (stacks.empty()) {
            std::cout << "  All stacks empty, returning -1\n\n";
            return -1;
        }

        // Pop from rightmost non-empty stack
        int val = stacks.back().top();
        stacks.back().pop();
        int idx = stacks.size() - 1;
        std::cout << "  Popped " << val << " from stack " << idx << "\n";

        // This stack now has space, add to heap
        available.push(idx);

        printState();
        return val;
    }

    int popAtStack(int index) {
        std::cout << "POP_AT_STACK(" << index << ")\n";

        if (index >= (int)stacks.size() || stacks[index].empty()) {
            std::cout << "  Stack " << index << " doesn't exist or empty, returning -1\n\n";
            return -1;
        }

        bool wasFull = ((int)stacks[index].size() == capacity);
        int val = stacks[index].top();
        stacks[index].pop();
        std::cout << "  Popped " << val << " from stack " << index << "\n";

        // If stack was full, it now has space
        if (wasFull) {
            available.push(index);
            std::cout << "  Stack " << index << " was full, now added to available\n";
        }

        printState();
        return val;
    }

private:
    void printState() {
        std::cout << "  State: [";
        for (size_t i = 0; i < stacks.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << "[";

            // Copy stack to print (ugly but necessary for demo)
            std::stack<int> copy = stacks[i];
            std::vector<int> vals;
            while (!copy.empty()) {
                vals.push_back(copy.top());
                copy.pop();
            }
            for (int j = vals.size() - 1; j >= 0; j--) {
                if (j < (int)vals.size() - 1) std::cout << ",";
                std::cout << vals[j];
            }
            std::cout << "]";
        }
        std::cout << "]\n\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    DinnerPlates* dp = nullptr;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string op;
        iss >> op;

        if (op == "init") {
            int cap;
            iss >> cap;
            delete dp;
            dp = new DinnerPlates(cap);
        } else if (op == "push") {
            int val;
            iss >> val;
            dp->push(val);
        } else if (op == "pop") {
            int result = dp->pop();
            std::cout << "  Returned: " << result << "\n\n";
        } else if (op == "popAt") {
            int idx;
            iss >> idx;
            int result = dp->popAtStack(idx);
            std::cout << "  Returned: " << result << "\n\n";
        }
    }

    delete dp;
    return 0;
}
