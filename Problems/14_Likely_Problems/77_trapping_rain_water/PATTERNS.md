# Patterns to Recognize - Trapping Rain Water

## Pattern Category
**Two Pointers / Monotonic Stack / Prefix-Suffix**

## Recognition Triggers

1. **"Elevation map"** - Heights forming valleys
2. **"Trap water/rain"** - Fill gaps between bars
3. **"Bar graph"** - Array as vertical bars
4. **"How much water"** - Volume calculation

## Core Insight

Water at position i depends on walls to left AND right:
```
water[i] = min(maxLeft[i], maxRight[i]) - height[i]
```

The water level is limited by the SHORTER of the two boundary walls.

## Three Approaches

### Approach 1: Precompute Arrays (DP)
```cpp
// O(n) time, O(n) space
vector<int> maxLeft(n), maxRight(n);

// Compute max height to left of each position
maxLeft[0] = height[0];
for (int i = 1; i < n; i++)
    maxLeft[i] = max(maxLeft[i-1], height[i]);

// Compute max height to right of each position
maxRight[n-1] = height[n-1];
for (int i = n-2; i >= 0; i--)
    maxRight[i] = max(maxRight[i+1], height[i]);

// Calculate water
int water = 0;
for (int i = 0; i < n; i++)
    water += min(maxLeft[i], maxRight[i]) - height[i];
```

### Approach 2: Two Pointers (Optimal)
```cpp
// O(n) time, O(1) space
int left = 0, right = n - 1;
int maxLeft = 0, maxRight = 0;
int water = 0;

while (left < right) {
    if (height[left] < height[right]) {
        if (height[left] >= maxLeft)
            maxLeft = height[left];
        else
            water += maxLeft - height[left];
        left++;
    } else {
        if (height[right] >= maxRight)
            maxRight = height[right];
        else
            water += maxRight - height[right];
        right--;
    }
}
```

### Approach 3: Monotonic Stack
```cpp
// O(n) time, O(n) space
stack<int> st;  // indices of decreasing heights
int water = 0;

for (int i = 0; i < n; i++) {
    while (!st.empty() && height[i] > height[st.top()]) {
        int mid = st.top(); st.pop();
        if (st.empty()) break;

        int left = st.top();
        int width = i - left - 1;
        int bounded_height = min(height[left], height[i]) - height[mid];
        water += width * bounded_height;
    }
    st.push(i);
}
```

## Why Two Pointers Works

Key insight: we process from the side with the SMALLER known boundary.

```
If height[left] < height[right]:
    - We KNOW right boundary is at least height[right]
    - So water at left depends only on maxLeft
    - We can safely compute water[left] and move left++

If height[right] <= height[left]:
    - We KNOW left boundary is at least height[left]
    - So water at right depends only on maxRight
    - We can safely compute water[right] and move right--
```

This eliminates the need to precompute arrays.

## Visual Walkthrough (Two Pointers)

```
height = [0,1,0,2,1,0,1,3,2,1,2,1]
          L                     R

Step 1: height[L]=0 < height[R]=1
        maxLeft=0, 0 >= 0, update maxLeft=0
        water += 0, L++

Step 2: height[L]=1 >= height[R]=1
        maxRight=0, 1 >= 0, update maxRight=1
        water += 0, R--

... continue until L >= R
```

## Time & Space Complexity

| Approach | Time | Space | Notes |
|----------|------|-------|-------|
| DP Arrays | O(n) | O(n) | Easy to understand |
| Two Pointers | O(n) | O(1) | Optimal |
| Stack | O(n) | O(n) | Layer by layer |

## Common Mistakes

1. **Off-by-one**: Forgetting that water can be 0 or negative (take max with 0)
2. **Edge cases**: Single bar, two bars, monotonic array
3. **Two-pointer logic**: Moving wrong pointer
4. **Stack emptiness**: Must check stack not empty after pop

## Interview Discussion Points

1. **Start with brute force**: O(n^2) - for each position, scan left and right
2. **Optimize with DP**: Precompute maxLeft, maxRight arrays
3. **Optimize space**: Two pointers eliminates arrays
4. **Alternative view**: Stack processes "horizontally" layer by layer

## C++11 Specific Notes

```cpp
#include <vector>
#include <stack>
#include <algorithm>

// Two-pointer approach
int trap(std::vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;  // Need at least 3 bars

    int left = 0, right = n - 1;
    int maxL = 0, maxR = 0;
    int water = 0;

    while (left < right) {
        if (height[left] < height[right]) {
            maxL = std::max(maxL, height[left]);
            water += maxL - height[left];
            left++;
        } else {
            maxR = std::max(maxR, height[right]);
            water += maxR - height[right];
            right--;
        }
    }

    return water;
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Heights** | `vector<int>` | Dynamic array |
| **Stack** | `stack<int>` | Monotonic stack approach |
| **Max** | `std::max` | Compare boundaries |
| **Indices** | `int left, right` | Two pointers |

## Connection to Rectangle Problems

Trapping Rain Water is a 1D problem about vertical extent.
Rectangle Union (problem 76) is 2D.

Both share the concept of "bounded regions" but use different techniques:
- Rain water: Two pointers or stack (1D boundaries)
- Rectangles: Sweep line + interval merging (2D boundaries)

The 2D version (Trapping Rain Water II, LeetCode 407) uses BFS with a min-heap.
