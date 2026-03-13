# Patterns to Recognize - Container With Most Water

## Pattern Category
**Two Pointers (Greedy)**

## Recognition Triggers

1. **"Container"** - Two boundaries forming a vessel
2. **"Most water"** - Maximize area
3. **"Two lines"** - Pair selection
4. **"Cannot slant"** - Rectangle area

## Core Insight

Area = width * min(height[left], height[right])

We have two variables to optimize:
- **Width**: distance between lines
- **Height**: minimum of the two line heights

Two pointers starting at maximum width, greedily move the shorter line.

## Why Greedy Works

### The Decision
At each step, we must move either `left++` or `right--`.

### The Logic
If `height[left] < height[right]`:
- Current area = (right - left) * height[left]
- Moving `right--` would: decrease width, height stays at most height[left]
- Moving `left++` might: decrease width, but height might increase

**Key**: The shorter line is the bottleneck. Keeping it can only maintain or worsen the result.

### Proof Sketch
Suppose optimal pair is (i, j) and we're at (left, right) with left <= i and j <= right.
- If we skip the optimal pair, our greedy rule ensures we don't miss it
- The shorter line can never be part of a better solution with the current longer line

## Algorithm

```cpp
int maxArea(vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int maxArea = 0;

    while (left < right) {
        int width = right - left;
        int h = min(height[left], height[right]);
        maxArea = max(maxArea, width * h);

        // Move the shorter line
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return maxArea;
}
```

## Visual Walkthrough

```
height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
          L                       R

Step 1: L=0, R=8
  width = 8, h = min(1,7) = 1, area = 8
  height[L]=1 < height[R]=7, move L++

Step 2: L=1, R=8
  width = 7, h = min(8,7) = 7, area = 49  <-- MAX
  height[L]=8 > height[R]=7, move R--

Step 3: L=1, R=7
  width = 6, h = min(8,3) = 3, area = 18
  height[L]=8 > height[R]=3, move R--

... continue until L >= R

Answer: 49
```

## Time & Space Complexity

**Time: O(n)** - Each pointer moves at most n times
**Space: O(1)** - Only two pointers

Compare to brute force: O(n^2) to check all pairs.

## Common Mistakes

1. **Moving wrong pointer**: Must move the SHORTER line
2. **Tie-breaking**: When heights equal, can move either (both are potential bottlenecks)
3. **Off-by-one**: Width is `right - left`, not `right - left + 1`
4. **Confusing with rain water**: Different problem structure

## Interview Discussion Points

1. **Why start from ends?**
   - Maximizes initial width
   - Greedy eliminates suboptimal pairs

2. **Why move shorter line?**
   - Shorter line is the bottleneck
   - Keeping shorter and moving taller can only reduce area
   - Moving shorter might find a taller line

3. **Proof of correctness?**
   - Proof by contradiction
   - If we skip optimal pair, show it's impossible given greedy rule

4. **What if heights are equal?**
   - Move either one; both are valid
   - Neither can improve with current partner

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>

int maxArea(std::vector<int>& height) {
    int left = 0;
    int right = static_cast<int>(height.size()) - 1;
    int maxArea = 0;

    while (left < right) {
        // Compute area
        int w = right - left;
        int h = std::min(height[left], height[right]);
        maxArea = std::max(maxArea, w * h);

        // Greedy move
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return maxArea;
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Heights** | `vector<int>` | Dynamic array |
| **Pointers** | `int left, right` | Track boundaries |
| **Min/Max** | `std::min`, `std::max` | Compare heights, track max |

## Comparison with Trapping Rain Water

```
Container With Most Water:
  - Find BEST pair of lines
  - Interior bars don't matter
  - Water level = min(two chosen lines)
  - Single container

Trapping Rain Water:
  - Use ALL bars
  - Interior bars create valleys
  - Water level at each position = min(maxLeft, maxRight)
  - Multiple "pools"
```

Both use two pointers but with different semantics.
