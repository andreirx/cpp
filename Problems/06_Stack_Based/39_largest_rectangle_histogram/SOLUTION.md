# Largest Rectangle in Histogram - Solution

## The Core Insight

For each bar, find how far left and right it can extend while remaining the shortest bar. The area is `height × width`. Use monotonic stack to find boundaries efficiently.

## Why Monotonic Stack?

When we encounter a shorter bar, all taller bars in the stack have found their right boundary. Pop and calculate their areas.

## Approach: Monotonic Increasing Stack

### Algorithm Steps

```
1. Push sentinel -1 to stack (handles left boundary)
2. For each bar i:
   a. While stack.top() != -1 AND heights[stack.top()] > heights[i]:
      - Pop index h
      - Width = i - stack.top() - 1
      - Area = heights[h] × width
      - Update maxArea
   b. Push i
3. Process remaining bars (right boundary is n)
4. Return maxArea
```

### Walkthrough Example

```
heights = [2, 1, 5, 6, 2, 3]

stack = [-1]

i=0, h=2: push → stack=[-1,0]
i=1, h=1: heights[0]=2 > 1
          pop 0, width=1-(-1)-1=1, area=2×1=2, maxArea=2
          push 1 → stack=[-1,1]
i=2, h=5: push → stack=[-1,1,2]
i=3, h=6: push → stack=[-1,1,2,3]
i=4, h=2: heights[3]=6 > 2
          pop 3, width=4-2-1=1, area=6×1=6, maxArea=6
          heights[2]=5 > 2
          pop 2, width=4-1-1=2, area=5×2=10, maxArea=10
          push 4 → stack=[-1,1,4]
i=5, h=3: push → stack=[-1,1,4,5]

Process remaining (right boundary = 6):
  pop 5, width=6-4-1=1, area=3×1=3
  pop 4, width=6-1-1=4, area=2×4=8
  pop 1, width=6-(-1)-1=6, area=1×6=6

maxArea = 10
```

## Visual Explanation

```
heights: [2, 1, 5, 6, 2, 3]

     █
   █ █
   █ █   █
 █ █ █ █ █
 █ █ █ █ █ █
 0 1 2 3 4 5

Largest rectangle: height=5, width=2 (indices 2-3)
Area = 10
```

## Complexity Analysis

**Time: O(n)**
- Each bar pushed once, popped once

**Space: O(n)**
- Stack holds at most n+1 elements

## C++ Implementation

```cpp
int largestRectangleArea(vector<int>& heights) {
    int n = heights.size();
    int maxArea = 0;
    stack<int> st;
    st.push(-1);  // Sentinel

    for (int i = 0; i < n; i++) {
        while (st.top() != -1 && heights[st.top()] > heights[i]) {
            int h = st.top(); st.pop();
            int width = i - st.top() - 1;
            maxArea = max(maxArea, heights[h] * width);
        }
        st.push(i);
    }

    // Process remaining bars
    while (st.top() != -1) {
        int h = st.top(); st.pop();
        int width = n - st.top() - 1;
        maxArea = max(maxArea, heights[h] * width);
    }

    return maxArea;
}
```

## Why Sentinel (-1)?

When calculating width, we need: `right_boundary - left_boundary - 1`

For bars extending to the left edge, left_boundary is -1. The sentinel provides this consistently.

## Alternative: Add Zero Height at End

```cpp
heights.push_back(0);  // Forces all bars to be processed
```

This avoids the post-loop processing but modifies input.

## Edge Cases

1. **Single bar**: Return that bar's height
2. **All same height**: Return n × height
3. **Ascending**: Largest is at end
4. **Descending**: Each bar processed immediately
5. **Contains zero**: Splits into independent sections

## Relation to Maximal Rectangle in Matrix

The "Maximal Rectangle" problem in a binary matrix uses this as a subroutine:
- Treat each row as histogram base
- Heights = consecutive 1s above
- Apply largest rectangle for each row

## Why This is Tricky

The challenge is finding, for each bar:
- Left boundary: first shorter bar to the left
- Right boundary: first shorter bar to the right

Brute force is O(n²). Monotonic stack gives O(n) by processing all bars with same right boundary together.
