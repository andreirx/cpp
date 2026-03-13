# Trapping Rain Water

**Difficulty:** Hard
**Category:** Two Pointers, Stack, Dynamic Programming
**LeetCode:** 42

## Problem Statement

Given `n` non-negative integers representing an elevation map where the width of each bar is 1, compute how much water it can trap after raining.

## Constraints

- `n == height.length`
- `1 <= n <= 2 * 10^4`
- `0 <= height[i] <= 10^5`

## Examples

### Example 1
```
Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6

Visual:
       |
   |   || |
 | || ||||||
_____________
0 1 0 2 1 0 1 3 2 1 2 1

Water fills the gaps:
       |
   |~~~||~|
_|_||~||||||
0 1 0 2 1 0 1 3 2 1 2 1

Water trapped = 6 units
```

### Example 2
```
Input: height = [4,2,0,3,2,5]
Output: 9

    |
|   |
|~|~|
|~||~|
|~||~|
______
4 2 0 3 2 5

Water: (4-2) + (4-0) + (3-3) + (3-2) = 2 + 4 + 0 + 1 = 7... wait
Actually: at each position, water = min(maxLeft, maxRight) - height
```

### Example 3: No Water
```
Input: height = [1,2,3,4,5]
Output: 0

Monotonically increasing - no container formed.
```

## Key Insight

For each position `i`, the water level is determined by:
```
water[i] = min(maxLeft[i], maxRight[i]) - height[i]
```

Where:
- `maxLeft[i]` = maximum height to the left of i (including i)
- `maxRight[i]` = maximum height to the right of i (including i)

Water can only rise to the level of the shorter boundary wall.

## Why This Problem?

This is an interview classic. Tests understanding of:
- Prefix/suffix maximum computation
- Two-pointer optimization
- Stack-based monotonic processing
- Space-time tradeoffs

Multiple valid approaches exist - interviewer can probe depth of understanding.

## Related Problems

- Container With Most Water (LeetCode 11) - simpler, two-pointer
- Largest Rectangle in Histogram (LeetCode 84) - stack-based
- Skyline Problem (LeetCode 218) - sweep line
- Trapping Rain Water II (LeetCode 407) - 2D version, BFS
