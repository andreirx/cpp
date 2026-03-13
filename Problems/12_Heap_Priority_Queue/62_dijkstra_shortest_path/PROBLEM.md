# Dijkstra's Shortest Path Algorithm

## Problem Statement

Given a weighted directed graph with `n` nodes (numbered 0 to n-1), a list of edges where each edge is represented as `[from, to, weight]`, and a source node, find the shortest path distances from the source to all other nodes.

If a node is unreachable from the source, its distance should be -1.

## Examples

### Example 1:
```
Input:
n = 5, source = 0
edges = [[0,1,4], [0,2,1], [2,1,2], [1,3,1], [2,3,5], [3,4,3]]

Output: [0, 3, 1, 4, 7]

Explanation:
- Node 0: distance 0 (source)
- Node 1: 0 → 2 → 1 = 1 + 2 = 3
- Node 2: 0 → 2 = 1
- Node 3: 0 → 2 → 1 → 3 = 1 + 2 + 1 = 4
- Node 4: 0 → 2 → 1 → 3 → 4 = 1 + 2 + 1 + 3 = 7
```

### Example 2:
```
Input:
n = 3, source = 0
edges = [[0,1,1], [1,2,2]]

Output: [0, 1, 3]
```

### Example 3 (Unreachable node):
```
Input:
n = 4, source = 0
edges = [[0,1,1], [2,3,1]]

Output: [0, 1, -1, -1]
```

## Constraints

- 1 ≤ n ≤ 10^4
- 0 ≤ edges.length ≤ 10^5
- All edge weights are non-negative
- There may be multiple edges between two nodes
- There may be self-loops

## Follow-up

1. Can you reconstruct the actual shortest path, not just the distance?
2. How would you handle negative edge weights? (Hint: Bellman-Ford)
3. How would you find the shortest path between all pairs of nodes? (Hint: Floyd-Warshall)
