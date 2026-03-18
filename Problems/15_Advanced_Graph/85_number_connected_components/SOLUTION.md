# Number of Connected Components - Solution

## The Core Insight

Start with n components (each node isolated). Each edge either:
1. Connects two different components (reduces count by 1)
2. Connects two already-connected nodes (no change)

Union-Find tracks this efficiently.

## Problem Restatement

Given n nodes and edges, count disjoint sets after processing all edges.

## How Union-Find Works Under the Hood

Union-Find is the foundational data structure for problems 86 (Redundant Connection),
88 (Accounts Merge), and 121 (Min Cost to Connect All Points). Understanding its
internals here is prerequisite to those problems.

### The Data Structure: A Forest of Trees

Union-Find maintains a **forest** — a collection of trees, one per connected component.
Each node stores a pointer to its parent. The root of each tree points to itself.

```
Initial state (5 nodes):          After union(0,1):
  0  1  2  3  4                     1     2  3  4
  (each is its own root)            |
                                    0

After union(1,2):                 After union(3,4):
    2     3  4                        2       4
    |                                 |       |
    1                                 1       3
    |                                 |
    0                                 0
```

Two nodes are in the same component if and only if they have the same root. **find(x)**
walks up the parent pointers until it reaches a root (a node where parent[x] == x).

### Path Compression: Why It's Essential

Without path compression, find() can be O(n). If unions always attach to the same side,
the tree degenerates into a linked list:

```
Worst case without balancing:    After find(0) WITH path compression:
  4                                4
  |                              / | \ \
  3                             0  1  2  3
  |
  2                              Every node now points directly to root.
  |                              Future find() calls are O(1).
  1
  |
  0
find(0) = O(n)                  find(0) = O(1)
```

Path compression flattens the tree during find(). Every node touched during the walk
gets rewired to point directly to the root. This makes future queries on the same nodes
near-instant.

Two implementation variants:
- **Full compression (recursive)**: `parent[x] = find(parent[x])` — every node on the
  path points to root after one find. Requires recursion stack.
- **Path halving (iterative)**: `parent[x] = parent[parent[x]]` — each node skips one
  level during traversal. Avoids recursion, slightly less compression per call, same
  amortized bound.

### Union by Rank: Why It Matters

Without rank-based merging, the order of union operations can create degenerate chains
even with path compression:

```
union(0,1), union(2,1), union(3,2) with naive "always attach second to first":
  0 -> 1 -> 2 -> 3     (depth 3, chain)

With union by rank (attach shorter tree under taller):
  After union(0,1): rank[1]=1      After union(2,1):
      1                                1
      |                               / \
      0                              0   2

  After union(3,2):
      1
     /|\
    0  2  3                         (depth 1, balanced)
```

Rank tracks an upper bound on tree height. Attaching the shorter tree under the taller
one guarantees O(log n) height even without path compression.

### The Inverse Ackermann Function

With both optimizations, each operation is O(alpha(n)) amortized, where alpha is the
inverse Ackermann function. For all practical purposes: **alpha(n) <= 4 for any n that
fits in the observable universe** (n up to 2^65536). It grows so slowly that it's
effectively constant.

This is provably near-optimal — no disjoint set data structure can beat O(alpha(n))
amortized per operation.

## Approach 1: Union-Find

### Data Structure

```
parent[i] = parent of node i
rank[i] = height of tree rooted at i (for balancing)

Initially: parent[i] = i, rank[i] = 0
```

### Two Key Operations

**Find(x)**: Get the root of x's component
```cpp
int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);  // Path compression
    }
    return parent[x];
}
```

**Union(x, y)**: Merge components of x and y
```cpp
bool unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return false;  // Already same component

    // Union by rank: attach smaller under larger
    if (rank[rx] < rank[ry]) swap(rx, ry);
    parent[ry] = rx;
    if (rank[rx] == rank[ry]) rank[rx]++;
    return true;  // Merged two components
}
```

### Algorithm

```
1. Initialize parent[i] = i for all nodes
2. components = n
3. For each edge (a, b):
   if (unite(a, b)) components--;
4. Return components
```

### Walkthrough Example

```
n = 5, edges = [[0,1], [1,2], [3,4]]

Initial: parent = [0,1,2,3,4], components = 5

Edge (0,1):
  find(0) = 0, find(1) = 1
  Different! Union: parent = [1,1,2,3,4]
  components = 4

Edge (1,2):
  find(1) = 1, find(2) = 2
  Different! Union: parent = [1,2,2,3,4]
  components = 3

Edge (3,4):
  find(3) = 3, find(4) = 4
  Different! Union: parent = [1,2,2,4,4]
  components = 2

Final: 2 components
  - {0, 1, 2}: find(0) = find(1) = find(2) = 2
  - {3, 4}: find(3) = find(4) = 4
```

## Why Path Compression Works

Without path compression:
```
After multiple unions:
  0 -> 1 -> 2 -> 3 -> 4

find(0) traverses: 0 -> 1 -> 2 -> 3 -> 4 (O(n))
```

With path compression:
```
After find(0):
  0 -> 4
  1 -> 4
  2 -> 4
  3 -> 4

find(0) now: 0 -> 4 (O(1))
```

Path compression makes future finds faster by pointing directly to root.

## Why Union by Rank Works

Without rank:
```
Always attach second to first:
  union(0,1): 1 -> 0
  union(0,2): 2 -> 0
  union(0,3): 3 -> 0
  Balanced tree, height 1

But: union(1,0), union(2,1), union(3,2)
  0 -> 1 -> 2 -> 3
  Degenerate chain, height 3
```

With rank:
```
Always attach smaller tree under larger
Guarantees log(n) height
```

## Complexity Analysis

**Time: O(n + E * alpha(n))**
- Initialize parent array: O(n)
- Process E edges, each with find/union
- alpha(n) is inverse Ackermann - practically constant

**Space: O(n)**
- Parent array: n entries
- Rank array: n entries

## Approach 2: DFS

```cpp
int countComponents(int n, vector<pair<int,int>>& edges) {
    // Build adjacency list
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    // DFS from each unvisited node
    vector<bool> visited(n, false);
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, adj, visited);
            count++;
        }
    }
    return count;
}
```

**Time: O(V + E)**
**Space: O(V + E)** for adjacency list

## Which Approach to Choose?

| Factor | Union-Find | DFS |
|--------|------------|-----|
| Simpler code | No | Yes |
| Dynamic edges | Yes | No (need rebuild) |
| Connectivity queries | O(1) after build | O(V+E) each |
| Space | O(V) | O(V+E) |

Union-Find is preferred when:
- Edges added incrementally
- Need repeated "are X and Y connected?" queries
- Space is critical

DFS is preferred when:
- One-time computation
- Already have adjacency list
- Simpler implementation needed

## Edge Cases

1. **No edges**: Return n (each node is own component)
2. **Fully connected**: Return 1
3. **Self-loops**: Would not change connectivity (but problem says ai != bi)
4. **Single node**: Return 1
