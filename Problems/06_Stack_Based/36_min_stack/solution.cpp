/**
 * Min Stack
 * Design Problem - O(1) getMin
 *
 * ============================================================================
 * UNDER THE HOOD: std::stack Memory Layout
 * ============================================================================
 *
 * std::stack<T> is a container adapter wrapping std::deque<T> by default.
 *
 * We use TWO stacks:
 *
 *   std::stack<int> dataStack;   // Primary data storage
 *   std::stack<int> minStack;    // Tracks minimum at each "level"
 *
 *   Memory layout (both backed by deque):
 *
 *   dataStack:                    minStack:
 *   +--------+                    +--------+
 *   | deque  |                    | deque  |
 *   |  |     |                    |  |     |
 *   |  v     |                    |  v     |
 *   | [5,3,7]|                    | [5,3,3]|  <- min at each level
 *   +--------+                    +--------+
 *         ^                              ^
 *         |                              |
 *       top=7                          top=3 (current min)
 *
 * Alternative design: Store pairs (value, minAtThisLevel)
 * Trade-off: Pairs use more memory per element, but simpler code.
 * Two-stack approach: May use LESS memory if many non-minimum pushes.
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * The minimum can change ONLY when:
 * 1. We push a value <= current minimum (new min)
 * 2. We pop the current minimum value (revert to previous min)
 *
 * Key observation: Minimum values form a NON-INCREASING sequence as we push.
 * When we pop, we need to "remember" what the previous minimum was.
 *
 * Solution: minStack stores the minimum as it was at each push point.
 * - minStack.top() always contains current minimum
 * - Popping from minStack restores previous minimum
 *
 * ============================================================================
 * STACK INVARIANT (Two-Stack Version)
 * ============================================================================
 *
 * Invariant 1: |minStack| <= |dataStack|
 *   - We only push to minStack when new value <= current min
 *   - We pop from minStack only when popped value == min
 *
 * Invariant 2: minStack.top() == minimum of all elements in dataStack
 *   - This is the CURRENT minimum at any point
 *
 * Invariant 3: minStack is non-increasing from bottom to top
 *   - We only push values <= current top
 *   - Reading bottom-to-top shows "minimum history"
 *
 * Why <= instead of < when pushing to minStack?
 *   Consider: push(2), push(2), pop()
 *   If we used <: minStack = [2], after pop() minStack = [2] -- WRONG!
 *   With <=: minStack = [2,2], after pop() minStack = [2] -- CORRECT!
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time:
 * - push(): O(1) - one push to dataStack, at most one to minStack
 * - pop():  O(1) - one pop from dataStack, at most one from minStack
 * - top():  O(1) - direct access to dataStack.top()
 * - getMin(): O(1) - direct access to minStack.top()
 *
 * Space: O(n) where n = number of elements
 *   Worst case: All elements in decreasing order -> minStack has n elements
 *   Best case: All elements >= first element -> minStack has 1 element
 */

#include <iostream>
#include <fstream>
#include <stack>
#include <string>
#include <climits>

class MinStack {
private:
    std::stack<int> dataStack;  // Primary storage for all values
    std::stack<int> minStack;   // Auxiliary stack tracking minimums
    // minStack.top() is ALWAYS the current minimum of dataStack

public:
    void printState(const std::string& op) {
        std::cout << "  After " << op << ":\n";

        // Print data stack (must copy since stack has no iterators)
        std::stack<int> temp = dataStack;
        std::string dataStr;
        while (!temp.empty()) {
            dataStr = std::to_string(temp.top()) + (dataStr.empty() ? "" : ", ") + dataStr;
            temp.pop();
        }
        std::cout << "    Data stack: [" << dataStr << "]\n";

        // Print min stack
        temp = minStack;
        std::string minStr;
        while (!temp.empty()) {
            minStr = std::to_string(temp.top()) + (minStr.empty() ? "" : ", ") + minStr;
            temp.pop();
        }
        std::cout << "    Min stack:  [" << minStr << "]\n";

        if (!minStack.empty()) {
            std::cout << "    Current min: " << minStack.top() << "\n";
        }
        std::cout << "\n";
    }

    void push(int val) {
        std::cout << "push(" << val << ")\n";

        // Always push to data stack
        dataStack.push(val);

        // Push to minStack only if:
        // 1. minStack is empty (first element is always the min), OR
        // 2. val <= current minimum (new minimum or tie)
        //
        // Why <=? If we have duplicates of minimum value, we need to track
        // each occurrence. Otherwise, one pop would incorrectly remove the
        // minimum tracking for remaining duplicates.
        if (minStack.empty() || val <= minStack.top()) {
            minStack.push(val);
            std::cout << "  " << val << " <= current min, push to min stack\n";
        } else {
            std::cout << "  " << val << " > current min (" << minStack.top() << "), min unchanged\n";
        }
        printState("push");
    }

    void pop() {
        if (dataStack.empty()) return;

        int val = dataStack.top();
        std::cout << "pop() -> " << val << "\n";

        // If we're popping the current minimum, we must also pop from minStack
        // This "reveals" the previous minimum (or empties minStack if this was last element)
        //
        // Why equality check works: We only pushed to minStack when val <= min,
        // so if dataStack.top() == minStack.top(), this is the min we tracked.
        if (val == minStack.top()) {
            minStack.pop();
            std::cout << "  Popped value was min, pop from min stack too\n";
        }
        dataStack.pop();
        printState("pop");
    }

    int top() {
        // Direct access to most recent element - standard stack operation
        return dataStack.top();
    }

    int getMin() {
        // O(1) minimum access - this is the entire point of the data structure
        // minStack.top() is maintained to always be the minimum of dataStack
        return minStack.top();
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== MIN STACK ===\n";
    std::cout << "Design: Two stacks - data stack and min stack\n";
    std::cout << "Min stack tracks minimum at each level\n\n";

    MinStack minStack;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "push") {
            int val;
            fin >> val;
            minStack.push(val);
        } else if (op == "pop") {
            minStack.pop();
        } else if (op == "top") {
            std::cout << "top() -> " << minStack.top() << "\n\n";
        } else if (op == "getMin") {
            std::cout << "getMin() -> " << minStack.getMin() << "\n\n";
        }
    }

    std::cout << "=== OPERATIONS COMPLETE ===\n";
    return 0;
}
