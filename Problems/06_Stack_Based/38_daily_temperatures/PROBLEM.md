# Daily Temperatures

**Difficulty:** Medium
**Category:** Stack, Monotonic Stack

## Problem Statement
Given array of daily temperatures, return array where `answer[i]` is number of days to wait for warmer temperature.

## Key Insight
**Monotonic decreasing stack** - store indices of temperatures waiting for warmer day.

```cpp
vector<int> dailyTemperatures(vector<int>& temperatures) {
    int n = temperatures.size();
    vector<int> answer(n, 0);
    stack<int> st;  // Stack of indices

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
            int idx = st.top(); st.pop();
            answer[idx] = i - idx;
        }
        st.push(i);
    }
    return answer;
}
```

Monotonic Stack pattern: process elements when they're "resolved" by new element.
