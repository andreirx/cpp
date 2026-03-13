# Number of Islands

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, DFS, BFS, Union-Find

## Problem Statement

Given an `m x n` 2D binary grid `grid` which represents a map of `'1'`s (land) and `'0'`s (water), return the number of islands.

An **island** is surrounded by water and is formed by connecting adjacent lands horizontally or vertically. You may assume all four edges of the grid are surrounded by water.

## Constraints

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 300`
- `grid[i][j]` is `'0'` or `'1'`

## Examples

### Example 1
```
Input: grid = [
  ["1","1","1","1","0"],
  ["1","1","0","1","0"],
  ["1","1","0","0","0"],
  ["0","0","0","0","0"]
]
Output: 1
```

### Example 2
```
Input: grid = [
  ["1","1","0","0","0"],
  ["1","1","0","0","0"],
  ["0","0","1","0","0"],
  ["0","0","0","1","1"]
]
Output: 3
```

## Key Insight

This is a **connected components** problem on a grid. Each island is a connected component of '1's.

**Approach:**
1. Iterate through every cell
2. When you find an unvisited '1', start DFS/BFS to mark all connected '1's
3. Increment island count

## Interview Context

This is a common interview question. It maps directly to canvas concepts:
- **Canvas applications**: Connected objects on a canvas = islands
- Group selection, layer merging

Be ready to implement both DFS (recursive) and iterative (with explicit stack/queue) versions.
