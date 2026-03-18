# Critical Connections (Bridges) - Solution

## The Core Insight

A bridge is an edge that, when removed, increases the number of connected components. Tarjan's algorithm finds all bridges in O(V + E) using DFS with timestamps.

## Problem Restatement

Find all edges in an undirected graph whose removal disconnects the graph.

## The DFS Tree: Foundation of Tarjan's Algorithm

### What is a DFS Tree?

When DFS explores a graph, the edges it uses to **discover new nodes** form a tree — the
DFS tree. This tree is a spanning tree of the graph (touches every vertex, has V-1 edges).

```
Original graph:             DFS tree (starting at 0):
  0 -- 1 -- 3                 0
  |    |                      |
  +----2                      1
                             / \
                            2   3

Tree edges: 0-1, 1-2, 1-3   (used to discover new nodes)
Back edge:  2-0              (connects to already-visited ancestor)
```

The tree edges are the "skeleton" of the DFS traversal. Every other edge in the original
graph connects a node to one of its ancestors in the DFS tree — these are **back edges**.

### Edge Classification in Undirected Graphs

When DFS at node u examines an edge to node v:

- **Tree edge**: v is unvisited. DFS follows this edge to discover v. This edge becomes
  part of the DFS tree.
- **Back edge**: v is already visited and v is not u's parent in the DFS tree. This edge
  "reaches back" to an ancestor, creating an alternate path between its endpoints.

In undirected graphs, these are the only two types. (Forward edges and cross edges only
appear in directed graphs — in an undirected graph, DFS always discovers descendants
before siblings, so these cases can't arise.)

### Why Back Edges Are the Key to Bridge Detection

A back edge provides a **redundant path**. If node v has a descendant with a back edge
reaching up to u's ancestor, then the tree edge (u, v) is NOT a bridge — even if you
remove it, v's subtree can still reach the rest of the graph via the back edge.

A bridge exists precisely when a subtree has **no back edge reaching above its connection
point to the rest of the tree**.

## Key Definitions

### Discovery Time (disc[u])

The timestamp when node u is first visited in DFS. Assigned sequentially: the first node
visited gets disc=0, the next gets disc=1, etc.

disc[u] tells you **when** u was discovered. Nodes discovered earlier are "higher" in the
DFS tree (closer to the root).

### Low-Link Value (low[u])

The earliest discovery time reachable from u's subtree via any combination of tree edges
and back edges. low[u] answers: **"How high up the DFS tree can u or any of u's
descendants reach?"**

low[u] = min of:
1. disc[u] itself
2. disc[v] for all back edges (u, v) — u can directly reach ancestor v
3. low[v] for all tree edges (u, v) — u's child v might reach even higher

### Bridge Condition

Edge (u, v) is a bridge if and only if: **low[v] > disc[u]**

- low[v] > disc[u] means: v's subtree (including all back edges from descendants) cannot
  reach u or anything discovered before u. The ONLY connection from v's subtree to the
  rest of the graph is through edge (u, v). Removing it disconnects v's subtree. **Bridge.**
- low[v] <= disc[u] means: v's subtree has a back edge reaching u or higher. There's an
  alternate path. **Not a bridge.**

### Why disc[v] (Not low[v]) for Back Edge Updates

```cpp
// For back edge u -> v (v is visited ancestor, v != parent):
low[u] = min(low[u], disc[v]);   // CORRECT
low[u] = min(low[u], low[v]);    // WRONG in some cases
```

A back edge proves u can reach v directly, so we use disc[v]. We do NOT transitively
assume u can reach everything v can reach — that would propagate reachability through
bridges that shouldn't be counted as alternate paths. Using low[v] can cause false
negatives in bridge detection on certain graph structures.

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
