# Redundant Connection

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, Union-Find, Cycle Detection

## Problem Statement

In this problem, a tree is an **undirected graph** that is connected and has no cycles.

You are given a graph that started as a tree with `n` nodes labeled from `1` to `n`, with one additional edge added. The added edge has two **different** vertices chosen from `1` to `n`, and was not an edge that already existed. The graph is represented as an array `edges` of length `n` where `edges[i] = [ai, bi]` indicates that there is an edge between nodes `ai` and `bi` in the graph.

Return an edge that can be removed so that the resulting graph is a tree of `n` nodes. If there are multiple answers, return the answer that occurs **last** in the input.

## Constraints

- `n == edges.length`
- `3 <= n <= 1000`
- `edges[i].length == 2`
- `1 <= ai < bi <= edges.length`
- `ai != bi`
- There are no repeated edges.
- The given graph is connected.

## Examples

### Example 1
```
Input: edges = [[1,2],[1,3],[2,3]]
Output: [2,3]
Explanation:
  1 -- 2
  |  /
  3
  The edge [2,3] creates a cycle. Remove it.
```

### Example 2
```
Input: edges = [[1,2],[2,3],[3,4],[1,4],[1,5]]
Output: [1,4]
Explanation:
    5
    |
    1 -- 2
    |    |
    4 -- 3
  The edge [1,4] creates a cycle 1-2-3-4-1.
```

## Key Insight

This is **cycle detection** using Union-Find. Process edges in order:
- If two nodes are already connected, this edge creates a cycle
- The LAST such edge in the input is the answer

Why Union-Find is perfect:
- O(1) connectivity check (find)
- O(1) connection update (union)
- Process edges in order, first duplicate connection is the redundant edge

The constraint "return the last edge" means we want the last edge that would create a cycle when added.
