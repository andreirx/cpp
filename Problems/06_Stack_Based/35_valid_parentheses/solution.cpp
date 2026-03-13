/**
 * Valid Parentheses
 * Classic Stack Problem - Matching Brackets
 *
 * ============================================================================
 * UNDER THE HOOD: std::stack Memory Layout
 * ============================================================================
 *
 * std::stack is a CONTAINER ADAPTER, not a standalone container.
 * By default, std::stack<T> wraps std::deque<T>.
 *
 * Memory layout of std::deque (the default backing container):
 *
 *   std::stack<char> stk;
 *
 *   Stack object (on stack memory):
 *   +------------------+
 *   | deque object     |  <- std::stack wraps this
 *   | +-------------+  |
 *   | | map pointer |-----> [ptr0][ptr1][ptr2]...  (array of block pointers)
 *   | | size        |  |         |      |
 *   | | start iter  |  |         v      v
 *   | | end iter    |  |    [block0] [block1]...  (fixed-size blocks ~512 bytes)
 *   | +-------------+  |    ['(' ')'] ['[' ']']
 *   +------------------+
 *
 * Why deque as default (not vector)?
 * - Deque allows O(1) push/pop at BOTH ends
 * - No reallocation needed (just add new blocks)
 * - Stack only needs one end, but deque's memory model avoids copying
 *
 * Push/pop mechanics:
 * - push(): Appends to back of internal deque - O(1)
 * - pop():  Removes from back of internal deque - O(1)
 * - top():  Returns reference to back element - O(1)
 * - empty(): Checks if deque is empty - O(1)
 *
 * Note: std::stack does NOT expose iterators or random access.
 * This is intentional - it enforces LIFO semantics.
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * The stack tracks "pending obligations" - each opening bracket creates
 * an obligation that must be fulfilled by a matching closing bracket.
 *
 * Key properties:
 * 1. Opening brackets are ALWAYS pushed (create new obligation)
 * 2. Closing brackets must match the MOST RECENT opening bracket (stack top)
 * 3. Valid string = all obligations fulfilled (empty stack at end)
 *
 * ============================================================================
 * STACK INVARIANT
 * ============================================================================
 *
 * At any point during processing:
 * - Stack contains ONLY opening brackets '(', '[', '{'
 * - Stack order represents NESTING order (bottom = outermost, top = innermost)
 * - For valid strings: each closing bracket matches top, then removes it
 *
 * Invalid conditions detected:
 * 1. Closing bracket with empty stack (nothing to match)
 * 2. Closing bracket doesn't match top (wrong bracket type)
 * 3. Non-empty stack at end (unclosed brackets)
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time:  O(n) - Single pass through string, each char pushed/popped at most once
 * Space: O(n) - Worst case: all opening brackets (e.g., "((((")
 *
 * Each character is processed exactly once:
 * - Opening: 1 push operation
 * - Closing: 1 comparison + 1 pop operation (if match)
 *
 * Total operations <= 2n, hence O(n)
 */

#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <unordered_map>

void printStack(std::stack<char> s) {
    // Note: We pass by VALUE to avoid modifying original stack
    // This creates a copy - std::stack has no iterators, so we must pop to traverse
    std::cout << "  Stack (bottom->top): [";
    std::string content;
    while (!s.empty()) {
        content = s.top() + content;
        s.pop();
        if (!s.empty()) content = ", " + content;
    }
    std::cout << content << "]\n";
}

bool isValid(const std::string& s) {
    // Stack stores OPENING brackets only
    // Each entry represents an "obligation" that needs a matching closer
    std::stack<char> stk;

    // Mapping: closing bracket -> expected opening bracket
    // This lets us check in O(1) what opener should be at stack top
    std::unordered_map<char, char> pairs = {{')', '('}, {'}', '{'}, {']', '['}};

    std::cout << "\n=== STACK MATCHING ALGORITHM ===\n";
    std::cout << "Push opening brackets, pop and match closing\n\n";

    for (size_t i = 0; i < s.length(); ++i) {
        char c = s[i];
        std::cout << "Char " << i << ": '" << c << "'\n";

        if (c == '(' || c == '{' || c == '[') {
            // OPENING BRACKET: Create new obligation
            // Why push immediately? We don't know if it will be matched yet.
            // Stack records the ORDER in which obligations were created.
            stk.push(c);
            std::cout << "  Opening bracket -> push\n";
            printStack(stk);
        } else {
            // CLOSING BRACKET: Must fulfill most recent obligation (LIFO)

            // Check 1: Is there any obligation to fulfill?
            if (stk.empty()) {
                std::cout << "  X Stack empty, no match!\n";
                return false;
            }

            // Check 2: Does this closer match the most recent opener?
            // Why stack.top()? Because nested brackets must close inside-out.
            // "([])" is valid - the ] matches the [, not the (
            char top = stk.top();
            std::cout << "  Closing bracket, need '" << pairs[c] << "', got '" << top << "'\n";

            if (top != pairs[c]) {
                std::cout << "  X Mismatch!\n";
                return false;
            }

            // Match found: obligation fulfilled, remove from stack
            stk.pop();
            std::cout << "  Match! Pop\n";
            printStack(stk);
        }
        std::cout << "\n";
    }

    // Final check: Were ALL obligations fulfilled?
    // Empty stack = every opener had a matching closer
    bool valid = stk.empty();
    if (!valid) {
        std::cout << "Stack not empty - unmatched opening brackets\n";
    }
    return valid;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    std::string s;
    std::getline(fin, s);

    std::cout << "=== VALID PARENTHESES ===\n";
    std::cout << "Input: \"" << s << "\"\n";

    bool result = isValid(s);

    std::cout << "=== RESULT ===\n";
    std::cout << "Valid: " << (result ? "YES" : "NO") << "\n";

    return 0;
}
