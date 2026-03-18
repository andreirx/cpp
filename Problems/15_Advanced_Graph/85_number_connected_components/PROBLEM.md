# Number of Connected Components in an Undirected Graph

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, Union-Find, DFS, BFS

## Problem Statement

You have a graph of `n` nodes. You are given an integer `n` and an array `edges` where `edges[i] = [ai, bi]` indicates that there is an edge between `ai` and `bi` in the graph.

Return the number of **connected components** in the graph.

## Constraints

- `1 <= n <= 2000`
- `1 <= edges.length <= 5000`
- `edges[i].length == 2`
- `0 <= ai, bi < n`
- `ai != bi`
- There are no repeated edges.

## Examples

### Example 1
```
Input: n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
Explanation:
  Component 1: 0 - 1 - 2
  Component 2: 3 - 4
```

### Example 2
```
Input: n = 5, edges = [[0,1],[1,2],[2,3],[3,4]]
Output: 1
Explanation: All nodes are connected in one chain.
```

### Example 3
```
Input: n = 5, edges = []
Output: 5
Explanation: No edges, each node is its own component.
```

## Key Insight

This is the classic **connected components counting** problem. Two main approaches:

1. **Union-Find (Disjoint Set Union)**:
   - Initially n components
   - Each edge union reduces component count by 1 (if not already connected)
   - Final count after all edges

2. **DFS/BFS**:
   - Build adjacency list
   - Start DFS from each unvisited node
   - Each DFS start = one new component

Union-Find is more elegant and teaches a fundamental data structure.
DFS is more intuitive if you already know graph traversal.
