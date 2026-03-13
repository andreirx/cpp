# Evaluate Reverse Polish Notation

**Difficulty:** Medium
**Category:** Stack

## Problem Statement
Evaluate the value of an arithmetic expression in Reverse Polish Notation (postfix).

## Solution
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
            else st.push(a / b);  // Integer division truncates toward zero
        } else {
            st.push(stoi(token));
        }
    }
    return st.top();
}
```
