# Course Schedule

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, Topological Sort, BFS, DFS

## Problem Statement

There are a total of `numCourses` courses you have to take, labeled from `0` to `numCourses - 1`. You are given an array `prerequisites` where `prerequisites[i] = [ai, bi]` indicates that you **must** take course `bi` first if you want to take course `ai`.

Return `true` if you can finish all courses. Otherwise, return `false`.

## Constraints

- `1 <= numCourses <= 2000`
- `0 <= prerequisites.length <= 5000`
- `prerequisites[i].length == 2`
- `0 <= ai, bi < numCourses`
- All the pairs `prerequisites[i]` are **unique**

## Examples

### Example 1
```
Input: numCourses = 2, prerequisites = [[1,0]]
Output: true
Explanation: Take course 0 first, then course 1.
```

### Example 2
```
Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Explanation: Cycle: 0 requires 1, 1 requires 0. Impossible.
```

## Key Insight

This is **cycle detection in a directed graph**.
- Courses are nodes
- Prerequisites are directed edges
- If there's a cycle, we can't finish all courses

Two approaches:
1. **Kahn's Algorithm (BFS)**: Track in-degrees, process nodes with in-degree 0
2. **DFS**: Detect back edges (cycle indicators)
