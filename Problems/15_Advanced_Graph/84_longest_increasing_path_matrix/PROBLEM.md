# Longest Increasing Path in a Matrix

**Difficulty:** Hard
**Frequency:** High
**Category:** Graph, DFS, Memoization, Dynamic Programming

## Problem Statement

Given an `m x n` integers matrix, return the length of the **longest increasing path** in the matrix.

From each cell, you can either move in four directions: left, right, up, or down. You **may not** move diagonally or move outside the boundary (i.e., wrap-around is not allowed).

## Constraints

- `m == matrix.length`
- `n == matrix[i].length`
- `1 <= m, n <= 200`
- `0 <= matrix[i][j] <= 2^31 - 1`

## Examples

### Example 1
```
Input: matrix = [[9,9,4],[6,6,8],[2,1,1]]
Output: 4
Explanation: The longest increasing path is [1, 2, 6, 9].
```

### Example 2
```
Input: matrix = [[3,4,5],[3,2,6],[2,2,1]]
Output: 4
Explanation: The longest increasing path is [3, 4, 5, 6]. Moving diagonally is not allowed.
```

### Example 3
```
Input: matrix = [[1]]
Output: 1
```

## Key Insight

This is **DFS with memoization** on a grid. The "strictly increasing" constraint guarantees **no cycles**, making it a DAG (Directed Acyclic Graph) problem.

Two approaches:
1. **DFS + Memoization**: For each cell, compute longest path starting there, cache results
2. **Topological Sort (Kahn's)**: Process cells in order of value, propagate path lengths

Why memoization works:
- Once we know the longest path from cell (i,j), we never need to recompute it
- The increasing constraint means we can't revisit cells, so no cycle issues
- Each cell is computed exactly once: O(m*n) time
