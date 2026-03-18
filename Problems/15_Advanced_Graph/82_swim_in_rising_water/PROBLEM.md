# Swim in Rising Water (LeetCode 778)

## Problem Statement

You are given an `n x n` integer matrix `grid` where each value `grid[i][j]` represents the elevation at that point `(i, j)`.

The rain starts to fall. At time `t`, the depth of the water everywhere is `t`. You can swim from a square to another 4-directionally adjacent square if and only if the elevation of both squares is at most `t`.

You start at the top-left square `(0, 0)`. Return the least time until you can reach the bottom-right square `(n-1, n-1)`.

In other words: find the minimum `t` such that there exists a path from `(0,0)` to `(n-1,n-1)` where all cells on the path have elevation <= `t`.

## Examples

### Example 1:
```
Input:
grid = [[0,2],
        [1,3]]

Output: 3

Explanation:
At time 0: water level 0, can only be at (0,0) with elevation 0
At time 1: water level 1, can reach (1,0) with elevation 1
At time 2: water level 2, can reach (0,1) with elevation 2
At time 3: water level 3, can reach (1,1) with elevation 3
```

### Example 2:
```
Input:
grid = [[0,1,2,3,4],
        [24,23,22,21,5],
        [12,13,14,15,16],
        [11,17,18,19,20],
        [10,9,8,7,6]]

Output: 16

Explanation:
The optimal path visits cells with elevations:
0 -> 1 -> 2 -> 3 -> 4 -> 5 -> 16 -> 15 -> 14 -> 13 -> 12 -> 11 -> 10 -> 9 -> 8 -> 7 -> 6
Maximum elevation on path = 16
```

## Constraints

- n == grid.length
- n == grid[i].length
- 1 <= n <= 50
- 0 <= grid[i][j] < n^2
- Each value grid[i][j] is unique

## Key Observations

1. This is a **minimax path** problem: minimize the maximum cell value on path
2. Time t required = maximum elevation of any cell on the path
3. Two approaches work:
   - Binary search on t + BFS to check if path exists
   - Dijkstra variant (like "Path with Minimum Effort")
4. Answer >= max(grid[0][0], grid[n-1][n-1]) (must enter and exit)

## Follow-up

1. What if the grid values were not unique?
2. Can you solve this with Union-Find? (Hint: process cells by elevation)
3. How would you return the actual path?
