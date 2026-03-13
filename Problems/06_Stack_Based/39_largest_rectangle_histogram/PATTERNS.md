# Patterns to Recognize - Largest Rectangle in Histogram

## Pattern Category
**Monotonic Stack for Range Problems**

## Recognition Triggers

1. **"Largest rectangle"** - Area calculation
2. **"Histogram bars"** - Heights array
3. **"Contiguous bars"** - Range finding

## Key Insight

For each bar, find:
- Left boundary: first shorter bar on left
- Right boundary: first shorter bar on right
- Area = height × (right - left - 1)

Monotonic increasing stack finds boundaries efficiently.

## The Template

```cpp
int largestRectangleArea(vector<int>& heights) {
    stack<int> stk;
    int maxArea = 0;
    int n = heights.size();

    for (int i = 0; i <= n; i++) {
        int h = (i == n) ? 0 : heights[i];

        while (!stk.empty() && heights[stk.top()] > h) {
            int height = heights[stk.top()];
            stk.pop();
            int width = stk.empty() ? i : i - stk.top() - 1;
            maxArea = max(maxArea, height * width);
        }
        stk.push(i);
    }

    return maxArea;
}
```

## Why Add Sentinel (h=0 at end)?

Forces all remaining bars to be processed.
Without it, we'd need extra loop after main loop.

## Visual Example

```
heights = [2, 1, 5, 6, 2, 3]

At i=1 (h=1): Pop 2, width=1, area=2
At i=4 (h=2): Pop 6, width=1, area=6
              Pop 5, width=2, area=10 ← MAX
At i=6 (h=0): Pop 3, width=1, area=3
              Pop 2, width=4, area=8
              Pop 1, width=6, area=6
```

## Time & Space Complexity

- Time: O(n) - each bar pushed/popped once
- Space: O(n) for stack

## Common Mistakes

1. **Width calculation**: `stk.empty() ? i : i - stk.top() - 1`
2. **Missing sentinel**: Process remaining stack elements
3. **Off-by-one in width**: Not `i - stk.top()`, need `-1`

## Interview Discussion Points

1. **Why monotonic INCREASING stack?**
   - We want to find "next smaller" element
   - When current < stack top, we found right boundary
   - Stack top is left boundary

2. **Why is width calculation tricky?**
   - Width = right boundary - left boundary - 1
   - If stack empty after pop, left boundary is -1 (implicit)
   - So width = i - (-1) - 1 = i

3. **Alternative: Two passes approach**
   - First pass: find left boundary for each bar
   - Second pass: find right boundary
   - Third pass: calculate areas
   - Same O(n), but less elegant

4. **Why sentinel at end?**
   - Forces remaining bars to be popped
   - Without it, need cleanup loop

## C++11 Specific Notes

```cpp
#include <stack>
#include <vector>
#include <algorithm>  // std::max

std::stack<int> stk;  // Indices, not values

// Sentinel value technique
for (int i = 0; i <= n; i++) {
    int h = (i == n) ? 0 : heights[i];  // 0 at end pops all
    // ...
}

// Width calculation pattern
int width = stk.empty() ? i : i - stk.top() - 1;

// Area with std::max
maxArea = std::max(maxArea, height * width);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<int>` | Monotonic increasing order |
| **Max** | `std::max` | Update maximum area |
| **Sentinel** | Ternary operator | Clean sentinel handling |

**Hard problem:** This is a classic Hard problem. Master this pattern for rectangles, rain water, and stock span.

## Related Problems

- Maximal Rectangle (2D version)
- Trapping Rain Water
- Container With Most Water
