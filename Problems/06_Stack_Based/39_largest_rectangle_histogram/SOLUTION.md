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

## Why `i - stack.top() - 1` Gives the Correct Width

This is the hardest part of the problem. When we pop index `h`, the rectangle
at height `heights[h]` extends from some left boundary to some right boundary.
The formula computes `width = right_boundary - left_boundary - 1`, where:

- **Right boundary** = `i` (the current index that triggered the pop, because
  `heights[i] < heights[h]`)
- **Left boundary** = `stack.top()` after popping `h`

The right boundary is obvious: we popped `h` because `heights[h] > heights[i]`,
so `i` is the first bar to the right that is shorter than `heights[h]`.

The left boundary requires understanding a stack invariant.

### The Key Invariant

**Claim:** The element directly below `h` on the stack does not change between
the time `h` is pushed and the time `h` is popped.

**Why:** After `h` is pushed, any subsequent index `j > h` is pushed ON TOP of
`h`. To pop the element below `h`, you would first have to pop `h` itself
(stack is LIFO). Since `h` remains on the stack until index `i` triggers its
removal, nothing below `h` is disturbed.

This means `p = stack.top()` after popping `h` is the SAME element that was
below `h` when `h` was pushed.

### Why `p` Is the Left Boundary

When `h` was pushed, the algorithm first popped all elements with heights
strictly greater than `heights[h]`. After those pops, the new top was `p`, and
`heights[p] <= heights[h]` (otherwise `p` would have been popped too). Then `h`
was pushed on top of `p`.

Every index `k` in the range `(p, h)` — that is, `p < k < h` — either:
1. Was on the stack above `p` and was popped BEFORE `h` was pushed, because
   `heights[k] > heights[h]`. These bars are taller than `heights[h]`.
2. Was never on the stack (impossible — every index is pushed exactly once).

So every bar between `p` and `h` has height `>= heights[h]`.

Combined: every bar in `(p, i)` has height `>= heights[h]`. The rectangle at
height `heights[h]` spans indices `p+1` through `i-1`, giving width
`(i-1) - (p+1) + 1 = i - p - 1`.

### Visual Proof

```
heights: [2, 1, 5, 6, 2, 3]
indices:  0  1  2  3  4  5

When popping index 2 (height=5) at i=4:
  stack after pop: [-1, 1, ...], so p = 1 (height=1)

  Bars in range (1, 4): indices 2 and 3, heights 5 and 6
  Both >= 5 ✓

  Width = 4 - 1 - 1 = 2 (indices 2 and 3)
  Area = 5 × 2 = 10
```

### The Equal-Height Subtlety

The popping condition is `heights[stack.top()] > heights[i]` (strictly
greater). Bars with equal heights are NOT popped — they stay on the stack.
This means when multiple bars share the same height, earlier bars get
underestimated widths:

```
heights: [2, 2, 2]

Pop index 2: width = 3 - 1 - 1 = 1, area = 2×1 = 2  (underestimated)
Pop index 1: width = 3 - 0 - 1 = 2, area = 2×2 = 4  (underestimated)
Pop index 0: width = 3 - (-1) - 1 = 3, area = 2×3 = 6  (correct)
```

The LEFTMOST occurrence of each height always gets the correct full width,
because its left boundary is determined by a genuinely shorter bar (or the
sentinel). Since we only need the maximum area, not every bar's exact
rectangle, this is sufficient. The maximum is always captured by the leftmost
bar in any equal-height run.

Using `>=` instead of `>` for the pop condition would give correct widths for
every bar, but would also require handling the case where a popped bar's height
equals the current bar differently. The `>` version is simpler and correct for
the maximum-area objective.
