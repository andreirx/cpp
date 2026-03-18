# Path with Minimum Effort (LeetCode 1631)

## Problem Statement

You are a hiker preparing to traverse a 2D grid of heights. You start at the top-left cell `(0, 0)` and want to reach the bottom-right cell `(rows-1, columns-1)`.

You can move up, down, left, or right, and you wish to find a route that requires the **minimum effort**.

A route's **effort** is the **maximum absolute difference** in heights between two consecutive cells of the route.

Return the minimum effort required to travel from the top-left cell to the bottom-right cell.

## Examples

### Example 1:
```
Input:
heights = [[1,2,2],
           [3,8,2],
           [5,3,5]]

Output: 2

Explanation:
The route [1,3,5,3,5] has maximum absolute difference of 2 in consecutive cells.
Better than [1,2,2,2,5] which has max diff = 3.
```

### Example 2:
```
Input:
heights = [[1,2,3],
           [3,8,4],
           [5,3,5]]

Output: 1

Explanation:
Route [1,2,3,4,5] has max consecutive difference of 1.
```

### Example 3:
```
Input:
heights = [[1,2,1,1,1],
           [1,2,1,2,1],
           [1,2,1,2,1],
           [1,2,1,2,1],
           [1,1,1,2,1]]

Output: 0

Explanation:
All 1s path exists from start to end.
```

## Constraints

- rows == heights.length
- columns == heights[i].length
- 1 <= rows, columns <= 100
- 1 <= heights[i][j] <= 10^6

## Key Observations

1. NOT a shortest path by sum - we minimize the MAXIMUM edge weight
2. This is a "minimax" path problem
3. Dijkstra variant: instead of summing weights, track maximum weight on path
4. Alternative: Binary search + BFS (can we reach with effort <= X?)

## Follow-up

1. How would you return the actual path with minimum effort?
2. Can this be solved with Union-Find? (Hint: Kruskal's MST)
3. What if diagonal movement was allowed?
