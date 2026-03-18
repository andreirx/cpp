# Min Cost to Connect All Points

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, Minimum Spanning Tree, Union-Find, Kruskal's

## Problem Statement

You are given an array `points` where `points[i] = [xi, yi]` represents a point on the
2D plane. The cost of connecting two points `[xi, yi]` and `[xj, yj]` is the **Manhattan
distance** between them: `|xi - xj| + |yi - yj|`.

Return the **minimum cost** to make all points connected. All points are connected if
there is exactly one simple path between any two points.

## Constraints

- `1 <= points.length <= 1000`
- `-10^6 <= xi, yi <= 10^6`
- All pairs `(xi, yi)` are distinct.

## Examples

### Example 1
```
Input: points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
Output: 20

  (3,10)
    |
    | cost=9
    |
  (2,2)     (5,2)
   / \       /
  /   \     / cost=4
 /     \   /
(0,0)  (7,0)
cost=4  cost=4

MST edges: (2,2)-(5,2) cost 3, (0,0)-(2,2) cost 4,
           (5,2)-(7,0) cost 4, (2,2)-(3,10) cost 9
Total: 3 + 4 + 4 + 9 = 20
```

### Example 2
```
Input: points = [[3,12],[-2,5],[-4,1]]
Output: 18

  (3,12)
    |
    | cost=12
    |
 (-2,5)
    |
    | cost=6
    |
 (-4,1)

MST edges: (-4,1)-(-2,5) cost 6, (-2,5)-(3,12) cost 12
Total: 6 + 12 = 18
```

### Example 3
```
Input: points = [[0,0],[1,1],[1,0],[-1,1]]
Output: 4
```

## Key Insight

This is a **Minimum Spanning Tree** problem on a **complete graph**. Every point can
connect to every other point with cost = Manhattan distance. We need to select exactly
n-1 edges that connect all points with minimum total cost.

Kruskal's algorithm: sort all edges by weight, greedily add the cheapest edge that
doesn't create a cycle (checked via Union-Find). Stop when n-1 edges are added.

## Cross-References

- Problem 86 (Redundant Connection): Pure Union-Find — the data structure Kruskal's
  relies on for cycle detection
- Problem 81 (Path with Minimum Effort): Uses Kruskal's as an alternative approach —
  exploits the theorem that the minimax path between any two nodes lies on the MST
