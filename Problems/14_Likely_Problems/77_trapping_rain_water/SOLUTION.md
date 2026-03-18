# Trapping Rain Water - Solution

## The Core Insight

Water at each position is bounded by the minimum of:
- Maximum height to the left
- Maximum height to the right

```
water[i] = max(0, min(maxLeft[i], maxRight[i]) - height[i])
```

## Why This Formula Works (Physical Reasoning)

Imagine pouring water over the bars. At each position i, water rises until it spills
over one of the sides. The water level is determined by the **shorter** of the two
tallest walls — one on each side.

- If the tallest wall on the left is 5 and on the right is 3, water at position i can't
  be higher than 3 (it would spill over the right wall).
- If the bar at position i has height 1, then water depth at i = 3 - 1 = 2.
- If the bar at position i has height 4 (taller than the shorter wall), no water
  accumulates: min(5, 3) - 4 = -1, clamped to 0.

This per-position formula is the foundation. All four approaches below compute the same
values — they differ only in HOW they determine maxLeft and maxRight efficiently.

## How the Two-Pointer Invariant Works

The two-pointer approach (Approach 3 below) is the hardest to prove correct. The key
insight:

**You only need to know the boundary on ONE side to compute water at a position — as long
as you know the OTHER side is at least as tall.**

When `height[left] < height[right]`:
- We KNOW there exists a bar of height >= height[right] to the right of left
- So the water level at position `left` is limited by maxLeft, not the right side
- We don't need to know the exact maxRight — we know it's >= height[right] >= maxLeft
- Therefore: `water[left] = maxLeft - height[left]` (if positive)

This is why we always process from the side with the SHORTER bar: we can guarantee the
other side won't be the bottleneck.

**Invariant maintained throughout**: The unprocessed side always has a bar at least as
tall as the current max on the processed side.

## What is a Monotonic Stack (for Approach 4)

A monotonic stack is a stack where elements are maintained in strictly increasing or
decreasing order. When a new element violates the ordering, elements are popped until the
invariant is restored.

For this problem, we maintain a **decreasing** stack of bar heights (by index). When we
encounter a bar taller than the stack top:
- The stack top is the **bottom of a pool**
- The new stack top (after popping) is the **left wall**
- The current bar is the **right wall**
- We can compute the water trapped in this horizontal layer

The stack approach computes water **layer by layer horizontally**, while the other
approaches compute water **column by column vertically**. Both arrive at the same total.

Why decreasing order? Because water forms pools in valleys. A valley is a dip between
two taller bars. By maintaining decreasing order, each pop reveals a valley floor with
walls on both sides.

## Approach 1: Brute Force (For Understanding)

For each position, scan left and right to find boundaries.

```cpp
int trap(vector<int>& height) {
    int n = height.size();
    int water = 0;

    for (int i = 0; i < n; i++) {
        int maxLeft = 0, maxRight = 0;

        // Find max to the left
        for (int j = 0; j <= i; j++)
            maxLeft = max(maxLeft, height[j]);

        // Find max to the right
        for (int j = i; j < n; j++)
            maxRight = max(maxRight, height[j]);

        water += min(maxLeft, maxRight) - height[i];
    }

    return water;
}
```

**Time: O(n^2)**, Space: O(1)

## Approach 2: Precompute Arrays (DP)

Precompute maxLeft and maxRight for each position.

```cpp
int trap(vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;

    vector<int> maxLeft(n), maxRight(n);

    // Forward pass: compute max from left
    maxLeft[0] = height[0];
    for (int i = 1; i < n; i++)
        maxLeft[i] = max(maxLeft[i-1], height[i]);

    // Backward pass: compute max from right
    maxRight[n-1] = height[n-1];
    for (int i = n-2; i >= 0; i--)
        maxRight[i] = max(maxRight[i+1], height[i]);

    // Calculate water
    int water = 0;
    for (int i = 0; i < n; i++)
        water += min(maxLeft[i], maxRight[i]) - height[i];

    return water;
}
```

**Time: O(n)**, Space: O(n)

### Walkthrough

```
height:   [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
maxLeft:  [0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3]
maxRight: [3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 1]

water[i] = min(maxLeft[i], maxRight[i]) - height[i]

i=0: min(0,3) - 0 = 0
i=1: min(1,3) - 1 = 0
i=2: min(1,3) - 0 = 1  <-- water!
i=3: min(2,3) - 2 = 0
i=4: min(2,3) - 1 = 1  <-- water!
i=5: min(2,3) - 0 = 2  <-- water!
i=6: min(2,3) - 1 = 1  <-- water!
i=7: min(3,3) - 3 = 0
i=8: min(3,2) - 2 = 0
i=9: min(3,2) - 1 = 1  <-- water!
i=10: min(3,2) - 2 = 0
i=11: min(3,1) - 1 = 0

Total: 1 + 1 + 2 + 1 + 1 = 6
```

## Approach 3: Two Pointers (Optimal)

Key insight: We don't need both maxLeft and maxRight simultaneously.
Process from the side with the smaller known boundary.

```cpp
int trap(vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;

    int left = 0, right = n - 1;
    int maxLeft = 0, maxRight = 0;
    int water = 0;

    while (left < right) {
        if (height[left] < height[right]) {
            // Right side has a taller (or equal) bar
            // So water at left is bounded by maxLeft
            if (height[left] >= maxLeft) {
                maxLeft = height[left];  // Update max
            } else {
                water += maxLeft - height[left];  // Trap water
            }
            left++;
        } else {
            // Left side has a taller bar
            // So water at right is bounded by maxRight
            if (height[right] >= maxRight) {
                maxRight = height[right];  // Update max
            } else {
                water += maxRight - height[right];  // Trap water
            }
            right--;
        }
    }

    return water;
}
```

**Time: O(n)**, Space: O(1)

### Why This Works

When `height[left] < height[right]`:
- We KNOW there's a bar at least `height[right]` tall on the right
- So the water level at `left` is limited by `maxLeft`, not the right side
- We can safely calculate water at `left` and move on

When `height[right] <= height[left]`:
- We KNOW there's a bar at least `height[left]` tall on the left
- So the water level at `right` is limited by `maxRight`
- We can safely calculate water at `right` and move on

### Walkthrough (Two Pointers)

```
height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
          L                             R

maxLeft = 0, maxRight = 0, water = 0

Step 1: h[L]=0 < h[R]=1
        h[L]=0 >= maxLeft=0, so maxLeft = 0
        L++

Step 2: h[L]=1 >= h[R]=1
        h[R]=1 >= maxRight=0, so maxRight = 1
        R--

Step 3: h[L]=1 >= h[R]=2
        Wait, h[R] is now 2...
        h[L]=1 < h[R]=2
        h[L]=1 >= maxLeft=0, so maxLeft = 1
        L++

... (continue until L >= R)
```

## Approach 4: Monotonic Stack

Process "horizontally" - find pools layer by layer.

```cpp
int trap(vector<int>& height) {
    stack<int> st;  // Indices of bars in decreasing height order
    int water = 0;

    for (int i = 0; i < height.size(); i++) {
        // While current bar is taller than stack top
        while (!st.empty() && height[i] > height[st.top()]) {
            int mid = st.top();  // Bottom of the pool
            st.pop();

            if (st.empty()) break;  // No left wall

            int left = st.top();  // Left wall
            int width = i - left - 1;
            int bounded_height = min(height[left], height[i]) - height[mid];

            water += width * bounded_height;
        }
        st.push(i);
    }

    return water;
}
```

**Time: O(n)**, Space: O(n)

### Stack Intuition

The stack maintains bars in decreasing order. When we find a taller bar:
1. Pop the bottom of a potential pool
2. The new stack top is the left wall
3. Current bar is the right wall
4. Calculate water in this "layer"

```
height = [2, 1, 0, 1, 3]

i=0: push 0, stack = [0]
i=1: h[1]=1 < h[0]=2, push 1, stack = [0,1]
i=2: h[2]=0 < h[1]=1, push 2, stack = [0,1,2]
i=3: h[3]=1 > h[2]=0
     pop mid=2, left=1, width=3-1-1=1, bounded=min(1,1)-0=1
     water += 1
     h[3]=1 = h[1]=1, stop while
     push 3, stack = [0,1,3]
i=4: h[4]=3 > h[3]=1
     pop mid=3, left=1, width=4-1-1=2, bounded=min(1,3)-1=0
     water += 0
     h[4]=3 > h[1]=1
     pop mid=1, left=0, width=4-0-1=3, bounded=min(2,3)-1=1
     water += 3
     h[4]=3 > h[0]=2
     pop mid=0, stack empty, break
     push 4, stack = [4]

Total water = 1 + 0 + 3 = 4
```

## Complexity Comparison

| Approach | Time | Space | Best For |
|----------|------|-------|----------|
| Brute Force | O(n^2) | O(1) | Understanding only |
| DP Arrays | O(n) | O(n) | Clear logic |
| Two Pointers | O(n) | O(1) | **Optimal** |
| Stack | O(n) | O(n) | Alternative view |

## Edge Cases

1. **Empty or single bar**: Return 0
2. **Two bars**: Return 0 (need 3 to trap)
3. **Monotonic increasing**: No water
4. **Monotonic decreasing**: No water
5. **All same height**: No water
6. **V-shape**: [3,0,3] -> 3 units

## Interview Tips

1. **Start with brute force**: Show you understand the problem
2. **Identify redundancy**: "I'm recalculating maxLeft/maxRight repeatedly"
3. **Precompute**: DP arrays approach
4. **Optimize space**: Two pointers
5. **Know the stack exists**: Even if you don't implement it

The interviewer wants to see your optimization thought process, not just the final answer.
