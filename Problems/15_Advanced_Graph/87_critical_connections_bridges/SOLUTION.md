# Critical Connections (Bridges) - Solution

## The Core Insight

A bridge is an edge that, when removed, increases the number of connected components. Tarjan's algorithm finds all bridges in O(V + E) using DFS with timestamps.

## Problem Restatement

Find all edges in an undirected graph whose removal disconnects the graph.

## Key Definitions

### Discovery Time (disc[u])
The timestamp when node u is first visited in DFS.

### Low-Link Value (low[u])
The minimum discovery time reachable from u's DFS subtree, including:
1. u itself: disc[u]
2. Back edges from u: disc[v] for visited v (v != parent)
3. Descendants' low values: low[v] for tree edges

### Bridge Condition
Edge (u, v) is a bridge if and only if: **low[v] > disc[u]**

This means v's subtree cannot reach u or any ancestor of u without using the edge (u,v).

## Algorithm Walkthrough

```
Graph: 0 -- 1 -- 3
       |    |
       +----2

Adjacency list:
  0: [1, 2]
  1: [0, 2, 3]
  2: [0, 1]
  3: [1]

DFS from 0, time=0:

Visit 0:
  disc[0] = low[0] = 0
  time = 1

  Explore neighbor 1 (unvisited):
    Visit 1:
      disc[1] = low[1] = 1
      time = 2

      Explore neighbor 0 (parent, skip)

      Explore neighbor 2 (unvisited):
        Visit 2:
          disc[2] = low[2] = 2
          time = 3

          Explore neighbor 0 (visited, not parent):
            Back edge! low[2] = min(2, disc[0]) = min(2, 0) = 0

          Explore neighbor 1 (parent, skip)

        Return from 2:
          low[1] = min(low[1], low[2]) = min(1, 0) = 0

      Explore neighbor 3 (unvisited):
        Visit 3:
          disc[3] = low[3] = 3
          time = 4

          Explore neighbor 1 (parent, skip)
          No other neighbors

        Return from 3:
          low[1] = min(low[1], low[3]) = min(0, 3) = 0
          Check: low[3]=3 > disc[1]=1? YES -> BRIDGE (1,3)

    Return from 1:
      low[0] = min(low[0], low[1]) = min(0, 0) = 0
      Check: low[1]=0 > disc[0]=0? NO -> not a bridge

  Explore neighbor 2 (already visited)

Final:
  disc = [0, 1, 2, 3]
  low  = [0, 0, 0, 3]
  Bridges: [(1, 3)]
```

## Why the Condition Works

```
low[v] > disc[u] means:
  - v's lowest reachable ancestor has disc time > disc[u]
  - v cannot reach u or u's ancestors through any back edge
  - The only path from v to u is through edge (u,v)
  - Removing (u,v) disconnects v's subtree from rest of graph

low[v] <= disc[u] means:
  - v (or some descendant) can reach u or u's ancestor
  - There's an alternate path from v to u
  - Edge (u,v) is NOT critical
```

## Implementation Details

### Parent Tracking
In an undirected graph, edge (u,v) appears in both adjacency lists. When we go from u to v, we must not count v->u as a back edge (it's the same edge). We track parent to skip this.

### Low-Link Updates
```cpp
// For tree edge (u -> v):
low[u] = min(low[u], low[v]);  // v might reach something higher

// For back edge (u -> v, v visited and not parent):
low[u] = min(low[u], disc[v]); // u can reach v directly
```

Note: For back edges, use `disc[v]` not `low[v]`. Using `low[v]` can cause incorrect results in some edge cases.

## Complexity Analysis

**Time: O(V + E)**
- DFS visits each vertex once
- Each edge examined twice (once from each endpoint)

**Space: O(V + E)**
- Adjacency list: O(E)
- disc, low, visited arrays: O(V)
- Recursion stack: O(V)

## Edge Cases

1. **Single edge graph**: That edge is a bridge
2. **Complete graph**: No bridges (all edges have alternate paths)
3. **Tree**: Every edge is a bridge
4. **Disconnected graph**: Find bridges in each component

## Alternative: Brute Force

```cpp
// For each edge, remove it and check connectivity
for (each edge e) {
    remove e from graph
    if (not connected()) {
        bridges.push_back(e)
    }
    restore e
}
```

Time: O(E * (V + E)) - Too slow for large graphs

Tarjan's O(V + E) is essential for this problem's constraints.

## Related: Articulation Points

An articulation point (cut vertex) is a vertex whose removal disconnects the graph.

Similar algorithm, different condition:
- Root is articulation point if it has >= 2 children
- Non-root u is articulation point if any child v has `low[v] >= disc[u]`
