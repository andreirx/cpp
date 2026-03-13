/**
 * Evaluate Reverse Polish Notation (Postfix)
 *
 * ============================================================================
 * UNDER THE HOOD: std::stack Memory Layout
 * ============================================================================
 *
 * std::stack<int> uses std::deque<int> as backing container.
 *
 * For RPN evaluation, stack stores INTERMEDIATE RESULTS (integers):
 *
 *   Expression: 2 3 + 4 *
 *
 *   Step by step stack states:
 *   Token "2": push 2      Stack: [2]
 *   Token "3": push 3      Stack: [2, 3]
 *   Token "+": pop 3, 2    Stack: [] -> compute 2+3=5 -> push 5
 *                          Stack: [5]
 *   Token "4": push 4      Stack: [5, 4]
 *   Token "*": pop 4, 5    Stack: [] -> compute 5*4=20 -> push 20
 *                          Stack: [20]
 *
 *   Final result = stack.top() = 20
 *
 * Memory during evaluation:
 *   +----------------+
 *   | std::stack     |
 *   |   |            |
 *   |   v            |
 *   | deque<int>     |
 *   | [2][3][?][?]   |  <- deque blocks grow as needed
 *   +----------------+
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Reverse Polish Notation (RPN) aka Postfix:
 * - Operands come BEFORE operators: "2 3 +" means "2 + 3"
 * - NO PARENTHESES NEEDED - order of operations is explicit
 * - Perfect for stack-based evaluation
 *
 * Why postfix is stack-friendly:
 * - When we see a number: push it (might be needed later)
 * - When we see an operator: operands are on stack top
 * - Result goes back on stack (might be operand for next operator)
 *
 * Conversion insight:
 *   Infix:    ((2 + 3) * 4)
 *   Postfix:  2 3 + 4 *
 *
 * The stack naturally handles operator precedence that was encoded
 * during infix->postfix conversion.
 *
 * ============================================================================
 * STACK INVARIANT
 * ============================================================================
 *
 * For valid RPN expression:
 *
 * Invariant 1: Stack always contains only NUMBERS (intermediate results)
 *   - Operators are never pushed; they consume and produce values
 *
 * Invariant 2: After processing token i:
 *   |stack| = (number of operands seen) - (number of operators seen)
 *
 *   Why? Each operand adds 1, each operator removes 2 and adds 1 (net: -1)
 *
 * Invariant 3: For valid expression, final |stack| = 1
 *   - The single element is the final result
 *   - If |stack| != 1, expression was malformed
 *
 * Binary operator semantics:
 *   Stack: [..., a, b]  (b is top)
 *   Operator: op
 *   Result: a op b  (NOT b op a!)
 *
 *   For "-" and "/": ORDER MATTERS!
 *   "5 3 -" means 5 - 3 = 2, not 3 - 5 = -2
 *
 *   Code: int b = stk.top(); stk.pop();  // Second operand (popped first)
 *         int a = stk.top(); stk.pop();  // First operand
 *         result = a op b;
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time:  O(n) where n = number of tokens
 *   - Each token processed exactly once
 *   - Each number: 1 push
 *   - Each operator: 2 pops + 1 push + 1 computation
 *   - All operations O(1)
 *
 * Space: O(n) worst case
 *   - If all tokens are numbers followed by all operators
 *   - Example: "1 2 3 4 5 + + + +" -> stack reaches size 5
 *   - Typical case: O(log n) for balanced expressions
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stack>
#include <sstream>

void printStack(std::stack<int> stk) {
    // Pass by value to avoid modifying original (stack has no iterators)
    std::vector<int> v;
    while (!stk.empty()) {
        v.push_back(stk.top());
        stk.pop();
    }
    std::cout << "  Stack: [";
    for (int i = v.size() - 1; i >= 0; --i) {
        if (i < static_cast<int>(v.size()) - 1) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]\n";
}

bool isOperator(const std::string& s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int evalRPN(std::vector<std::string>& tokens) {
    // Stack stores INTEGER VALUES only (operands and intermediate results)
    // Operators are never stored - they trigger immediate computation
    std::stack<int> stk;

    std::cout << "\n=== STACK-BASED EVALUATION ===\n";
    std::cout << "Numbers -> push, Operators -> pop 2 and compute\n\n";

    for (const std::string& token : tokens) {
        std::cout << "Token: \"" << token << "\"\n";

        if (isOperator(token)) {
            // OPERATOR: Consume two operands, produce one result
            //
            // CRITICAL: Pop order matters for non-commutative operations!
            // Stack: [..., a, b] where b is top
            // For "a b op": we want a op b, so pop b first, then a
            int b = stk.top(); stk.pop();  // Second operand (was pushed last)
            int a = stk.top(); stk.pop();  // First operand (was pushed first)

            int result;
            if (token == "+") result = a + b;
            else if (token == "-") result = a - b;  // a - b, NOT b - a
            else if (token == "*") result = a * b;
            else result = a / b;  // Integer division, rounds toward zero in C++11

            // Note on integer division: C++11 guarantees truncation toward zero
            // -7 / 2 = -3 (not -4 as floor division would give)

            std::cout << "  Operator: " << a << " " << token << " " << b << " = " << result << "\n";

            // Push result back - becomes operand for future operators
            stk.push(result);
        } else {
            // OPERAND: Push to stack for future use
            // std::stoi converts string to int, handles negative numbers
            int num = std::stoi(token);
            std::cout << "  Push number: " << num << "\n";
            stk.push(num);
        }

        printStack(stk);
        std::cout << "\n";
    }

    // Final result is the only element remaining
    // Valid RPN: exactly one value left (all operands consumed by operators)
    return stk.top();
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<std::string> tokens(n);
    for (int i = 0; i < n; ++i) fin >> tokens[i];

    std::cout << "=== EVALUATE RPN ===\n";
    std::cout << "Expression: ";
    for (const auto& t : tokens) std::cout << t << " ";
    std::cout << "\n";

    int result = evalRPN(tokens);

    std::cout << "=== RESULT ===\n";
    std::cout << "Value: " << result << "\n";

    return 0;
}
