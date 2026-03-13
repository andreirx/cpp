# Evaluate Reverse Polish Notation - Solution

## The Core Insight

RPN (postfix notation) puts operators after operands. When we see an operator, apply it to the two most recent operands. A stack naturally tracks this.

## What is RPN?

```
Infix:   (2 + 3) * 4
Postfix: 2 3 + 4 *

Evaluation: 2 3 + → 5, then 5 4 * → 20
```

## Approach: Stack-Based Evaluation

### Algorithm Steps

```
For each token:
  If token is a number:
    Push to stack
  Else (operator):
    Pop b (second operand)
    Pop a (first operand)
    Compute a OP b
    Push result

Return stack.top()
```

### Walkthrough Example

```
tokens = ["2", "1", "+", "3", "*"]

"2": push → stack = [2]
"1": push → stack = [2, 1]
"+": pop 1, pop 2 → 2+1=3, push → stack = [3]
"3": push → stack = [3, 3]
"*": pop 3, pop 3 → 3*3=9, push → stack = [9]

Return 9
```

```
tokens = ["4", "13", "5", "/", "+"]

"4":  push → [4]
"13": push → [4, 13]
"5":  push → [4, 13, 5]
"/":  pop 5, pop 13 → 13/5=2, push → [4, 2]
"+":  pop 2, pop 4 → 4+2=6, push → [6]

Return 6
```

## C++ Implementation

```cpp
int evalRPN(vector<string>& tokens) {
    stack<int> st;

    for (const string& token : tokens) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            if (token == "+") st.push(a + b);
            else if (token == "-") st.push(a - b);
            else if (token == "*") st.push(a * b);
            else st.push(a / b);  // Integer division
        } else {
            st.push(stoi(token));
        }
    }

    return st.top();
}
```

## Complexity Analysis

**Time: O(n)** - process each token once

**Space: O(n)** - stack holds at most n/2 + 1 operands

## Critical: Operand Order

```cpp
int b = st.top(); st.pop();  // Second operand (top of stack)
int a = st.top(); st.pop();  // First operand

result = a OP b;  // NOT b OP a
```

For subtraction and division, order matters:
- "5 3 -" means 5 - 3 = 2, not 3 - 5 = -2

## Edge Cases

1. **Single number**: ["42"] → return 42
2. **Negative numbers**: ["-2", "3", "+"] → 1
3. **Division truncation**: "7 2 /" → 3 (toward zero)
4. **Large expressions**: Stack handles any length

## Division Behavior

Problem specifies truncation toward zero:
- 7 / 2 = 3
- -7 / 2 = -3 (not -4)

C++ integer division naturally truncates toward zero.

## Why RPN is Used

1. **No parentheses needed**: Operator precedence implicit
2. **Simple parsing**: Left-to-right evaluation
3. **Stack-based calculators**: HP calculators, Forth language
4. **Compiler intermediate**: Expression trees to RPN

## Converting Infix to RPN (Shunting Yard)

If asked to convert infix to postfix:

```
1. Numbers go directly to output
2. Operators go to operator stack
   - Pop higher/equal precedence operators to output first
3. '(' pushed to stack
4. ')' pops until matching '('
5. End: pop all operators to output
```

Example: "3 + 4 * 2" → "3 4 2 * +"
