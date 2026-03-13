# Container With Most Water

**Difficulty:** Medium
**Category:** Two Pointers, Greedy
**LeetCode:** 11

## Problem Statement

You are given an integer array `height` of length `n`. There are `n` vertical lines drawn such that the two endpoints of the `i`th line are `(i, 0)` and `(i, height[i])`.

Find two lines that together with the x-axis form a container, such that the container contains the most water.

Return the maximum amount of water a container can store.

**Note:** You may not slant the container.

## Constraints

- `n == height.length`
- `2 <= n <= 10^5`
- `0 <= height[i] <= 10^4`

## Examples

### Example 1
```
Input: height = [1,8,6,2,5,4,8,3,7]
Output: 49

Visual:
    |       |
    |       |   |
    |   |   |   |
    |   |   |   |
    |   | | |   |
    |   | | | | |
    | | | | | | | |
  | | | | | | | | |
  1 8 6 2 5 4 8 3 7
    ^           ^
    L           R

Container between lines at index 1 (h=8) and index 8 (h=7):
  width = 8 - 1 = 7
  height = min(8, 7) = 7
  area = 7 * 7 = 49
```

### Example 2
```
Input: height = [1,1]
Output: 1

Only two lines: width=1, height=min(1,1)=1, area=1
```

### Example 3
```
Input: height = [4,3,2,1,4]
Output: 16

Container between first and last (both h=4):
  width = 4 - 0 = 4
  height = min(4, 4) = 4
  area = 4 * 4 = 16
```

## Key Insight

Area = width * min(height[left], height[right])

Start with maximum width (left=0, right=n-1). To potentially increase area:
- Moving the taller line inward can only DECREASE area (width decreases, height can't increase beyond shorter line)
- Moving the shorter line inward MIGHT increase area (height might increase enough to compensate for width loss)

Greedy: always move the shorter line.

## Difference from Trapping Rain Water

| Aspect | Container With Most Water | Trapping Rain Water |
|--------|---------------------------|---------------------|
| What we find | Two lines forming ONE container | Water trapped by ALL bars |
| Lines used | Just 2 lines | All bars contribute |
| Interior | Ignored | Bars inside affect water level |
| Output | Max area of single container | Total water across all gaps |

## Why This Problem?

Classic two-pointer problem demonstrating:
- Greedy decision making
- Proof by contradiction for correctness
- O(n) from O(n^2) brute force

## Related Problems

- Trapping Rain Water (LeetCode 42) - More complex variant
- Largest Rectangle in Histogram (LeetCode 84) - Stack-based
- Maximal Rectangle (LeetCode 85) - 2D extension
