# Patterns to Recognize - Evaluate Reverse Polish Notation

## Pattern Category
**Stack for Expression Evaluation**

## Recognition Triggers

1. **"Reverse Polish" or "Postfix"** - Operands before operator
2. **"Evaluate expression"** - Stack-based evaluation
3. **"Valid expression"** - No need for parentheses handling

## Key Insight

RPN eliminates need for parentheses and precedence rules:
- Numbers: push to stack
- Operators: pop two, compute, push result

## The Template

```cpp
int evalRPN(vector<string>& tokens) {
    stack<int> stk;

    for (const string& token : tokens) {
        if (isOperator(token)) {
            int b = stk.top(); stk.pop();
            int a = stk.top(); stk.pop();
            if (token == "+") stk.push(a + b);
            else if (token == "-") stk.push(a - b);
            else if (token == "*") stk.push(a * b);
            else stk.push(a / b);  // Integer division
        } else {
            stk.push(stoi(token));
        }
    }

    return stk.top();
}
```

## Why RPN is Useful

Infix: `(3 + 4) * 2` requires parentheses
RPN: `3 4 + 2 *` — no ambiguity, left to right

Compilers convert infix to RPN for easier evaluation.

## Time & Space Complexity

- Time: O(n)
- Space: O(n) for stack

## Common Mistakes

1. **Order of operands**: `a - b` not `b - a` (pop order matters)
2. **Integer division truncation**: C++ truncates toward zero
3. **Negative numbers as strings**: "-123" needs proper parsing

## Interview Discussion Points

1. **Why is RPN useful?**
   - No parentheses needed
   - No operator precedence rules
   - Easy to evaluate with stack
   - Compilers convert infix → RPN

2. **Order of operands for subtraction/division?**
   - Pop order: b first, then a
   - Compute: a op b (not b op a)
   - `a - b` where a was pushed first

3. **Integer division behavior?**
   - C++ truncates toward zero
   - `-7 / 2 = -3` (not -4)
   - Same as Python's `int()` truncation

4. **How to check if token is operator?**
   - Compare string length first
   - Single char: could be operator or digit
   - Negative numbers: "-123" is number, "-" is operator

## C++11 Specific Notes

```cpp
#include <stack>
#include <string>
#include <vector>

// Check if operator
bool isOperator(const std::string& s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

// String to int (C++11)
stk.push(std::stoi(token));

// Range-based for with const reference
for (const std::string& token : tokens) {
    // Avoid string copy
}

// Integer division truncates toward zero in C++
int result = a / b;  // -7/2 = -3
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<int>` | Operand storage |
| **String Parse** | `std::stoi` | Token to integer (C++11) |
| **Iteration** | `const std::string&` | Avoid copies |
| **Comparison** | String `==` | Check operator type |

**Compiler relevance:** RPN is how compilers actually evaluate expressions internally. Shows understanding of expression parsing.

## Related Problems

- Basic Calculator
- Basic Calculator II
- Infix to Postfix conversion
- Expression Add Operators
