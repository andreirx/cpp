# Largest Rectangle in Histogram

**Difficulty:** Hard
**Category:** Stack, Monotonic Stack

## Problem Statement
Given array of bar heights, find area of largest rectangle that can be formed.

## Key Insight
For each bar, find how far left and right it can extend. Use monotonic stack.

```cpp
int largestRectangleArea(vector<int>& heights) {
    stack<int> st;
    int maxArea = 0;
    int n = heights.size();

    for (int i = 0; i <= n; i++) {
        int h = (i == n) ? 0 : heights[i];

        while (!st.empty() && h < heights[st.top()]) {
            int height = heights[st.top()]; st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, height * width);
        }
        st.push(i);
    }
    return maxArea;
}
```

The trick: add a bar of height 0 at end to flush the stack.
