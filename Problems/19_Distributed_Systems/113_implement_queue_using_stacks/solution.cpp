/**
 * Implement Queue using Stacks
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Stacks are LIFO, queues are FIFO.
 * Two stacks can achieve FIFO: each reversal undoes the previous.
 *
 * Stack1 (input):  receives pushes
 * Stack2 (output): serves pops
 *
 * Transfer from input to output reverses order.
 * Elements popped from output come out in original push order.
 *
 * ============================================================================
 * AMORTIZED O(1)
 * ============================================================================
 *
 * Key: Only transfer when output is empty (lazy transfer).
 *
 * Each element is:
 * - Pushed to input: O(1)
 * - Transferred to output: O(1) (once per element)
 * - Popped from output: O(1)
 *
 * Total per element: O(3) = O(1) amortized
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>

class MyQueue {
private:
    std::stack<int> input;   // For push operations
    std::stack<int> output;  // For pop/peek operations

    /**
     * Transfer all elements from input to output.
     *
     * This reverses order, so oldest element ends up on top of output.
     * Called only when output is empty.
     */
    void transfer() {
        std::cout << "  [transfer] Moving " << input.size() << " elements from input to output\n";
        while (!input.empty()) {
            output.push(input.top());
            input.pop();
        }
    }

public:
    MyQueue() {
        std::cout << "[MyQueue] Initialized\n";
    }

    /**
     * Push element to back of queue.
     *
     * Simply push to input stack. O(1).
     */
    void push(int x) {
        input.push(x);
        std::cout << "[push] " << x << " | input size: " << input.size()
                  << ", output size: " << output.size() << "\n";
    }

    /**
     * Remove and return front element.
     *
     * If output empty, transfer from input first.
     * Then pop from output.
     *
     * Amortized O(1).
     */
    int pop() {
        if (output.empty()) {
            transfer();
        }
        int result = output.top();
        output.pop();
        std::cout << "[pop] " << result << " | input size: " << input.size()
                  << ", output size: " << output.size() << "\n";
        return result;
    }

    /**
     * Return front element without removing.
     *
     * Same logic as pop, but don't remove.
     */
    int peek() {
        if (output.empty()) {
            transfer();
        }
        int result = output.top();
        std::cout << "[peek] " << result << "\n";
        return result;
    }

    /**
     * Check if queue is empty.
     *
     * Queue is empty only if both stacks are empty.
     */
    bool empty() {
        bool result = input.empty() && output.empty();
        std::cout << "[empty] " << (result ? "true" : "false") << "\n";
        return result;
    }

    /**
     * Debug: print queue state
     */
    void debug() {
        std::cout << "  State: input stack has " << input.size()
                  << " elements, output stack has " << output.size() << " elements\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  operation [value]\n";
        std::cerr << "Operations: push x, pop, peek, empty\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== QUEUE USING STACKS ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    MyQueue queue;

    int n;
    fin >> n;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "push") {
            int x;
            fin >> x;
            queue.push(x);
        } else if (op == "pop") {
            queue.pop();
        } else if (op == "peek") {
            queue.peek();
        } else if (op == "empty") {
            queue.empty();
        }

        queue.debug();
    }

    std::cout << "\n=== DONE ===\n";

    return 0;
}
