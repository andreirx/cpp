# Valid Parentheses

**Difficulty:** Easy
**Category:** Stack, String

## Problem Statement
Given string with '()[]{}", return true if valid (properly opened/closed).

## Solution
```cpp
bool isValid(string s) {
    stack<char> st;
    unordered_map<char, char> pairs = {{')', '('}, {']', '['}, {'}', '{'}};

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty() || st.top() != pairs[c]) return false;
            st.pop();
        }
    }
    return st.empty();
}
```
