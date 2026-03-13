# Min Stack

**Difficulty:** Medium
**Category:** Stack, Design

## Problem Statement
Design a stack supporting push, pop, top, and retrieving minimum element in O(1).

## Key Insight
Store pairs (value, current_min) or use auxiliary min stack.

```cpp
class MinStack {
    stack<pair<int, int>> st;  // (value, min at this level)
public:
    void push(int val) {
        int newMin = st.empty() ? val : min(val, st.top().second);
        st.push({val, newMin});
    }

    void pop() { st.pop(); }

    int top() { return st.top().first; }

    int getMin() { return st.top().second; }
};
```
