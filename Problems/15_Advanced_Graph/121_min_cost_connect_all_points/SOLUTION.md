# Min Cost to Connect All Points - Solution

## Physical Intuition

You have cities on a map. You need to build roads so every city is reachable from every
other city. Building a road between two cities costs proportional to their Manhattan
distance. You want to spend the least total money.

You don't need a direct road between every pair — you just need enough roads that you can
drive between any two cities (possibly through intermediaries). The cheapest such network
is a tree: exactly n-1 roads for n cities. No loops, no redundancy. This is the Minimum
Spanning Tree.

## What is a Minimum Spanning Tree

Given a connected, weighted, undirected graph:
- **Spanning**: the tree includes every vertex in the graph
- **Tree**: it has exactly n-1 edges and no cycles
- **Minimum**: the sum of edge weights is minimized over all possible spanning trees

For n vertices, there are potentially enormous numbers of spanning trees. The MST is the
one (or one of the ones, if ties exist) with smallest total weight.

## Why This Problem is MST

The input is n points. The implicit graph is **complete** — every pair of points has an
edge with weight = Manhattan distance. That's n*(n-1)/2 edges. We need to select n-1 of
them to connect all points with minimum total cost. This is the definition of MST.

## Kruskal's Algorithm

Kruskal's builds the MST greedily from the edge perspective:

1. **Generate** all edges with their weights
2. **Sort** edges by weight (ascending)
3. **Iterate** through sorted edges. For each edge:
   - If the two endpoints are in different components: **add** the edge (it's useful)
   - If they're already connected: **skip** it (it would create a cycle)
4. **Stop** when n-1 edges have been added

The cycle detection in step 3 is exactly what Union-Find does. This is why Kruskal's
and Union-Find are inseparable — Union-Find is the engine inside Kruskal's.

## The Greedy Proof: Cut Property

Why is it safe to always pick the cheapest available edge? The **cut property** of MSTs:

> For any cut of the graph (a partition of vertices into two non-empty sets), the minimum
> weight edge crossing the cut is in some MST.

When Kruskal's picks the cheapest edge connecting two different components, it's picking
the minimum weight edge across the cut that separates those components. The cut property
guarantees this edge belongs to an MST.

This is a stronger guarantee than Dijkstra's greedy argument. Dijkstra says "first pop is
optimal for that node." The cut property says "this edge is in the globally optimal tree."

## Algorithm Steps

```
1. Generate all n*(n-1)/2 edges: (weight, point_i, point_j)
   where weight = |xi - xj| + |yi - yj|
2. Sort edges by weight ascending
3. Initialize Union-Find with n nodes
4. totalCost = 0, edgesUsed = 0
5. For each edge (w, u, v) in sorted order:
   a. If find(u) != find(v):
      - unite(u, v)
      - totalCost += w
      - edgesUsed++
      - If edgesUsed == n-1: return totalCost (MST complete)
6. Return totalCost
```

## Walkthrough Example

```
points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
Indices:    0      1      2      3      4

All edges (Manhattan distance):
  (0,1): |0-2|+|0-2| = 4      (0,2): |0-3|+|0-10| = 13
  (0,3): |0-5|+|0-2| = 7      (0,4): |0-7|+|0-0|  = 7
  (1,2): |2-3|+|2-10| = 9     (1,3): |2-5|+|2-2|  = 3
  (1,4): |2-7|+|2-0| = 7      (2,3): |3-5|+|10-2| = 10
  (2,4): |3-7|+|10-0| = 14    (3,4): |5-7|+|2-0|  = 4

Sorted by weight:
  3  (1,3)     -- cheapest
  4  (0,1)
  4  (3,4)
  7  (0,3)
  7  (0,4)
  7  (1,4)
  9  (1,2)
  10 (2,3)
  13 (0,2)
  14 (2,4)     -- most expensive

Kruskal's:

Edge (1,3) w=3:
  find(1)=1, find(3)=3 -> different components
  Unite. totalCost=3. edgesUsed=1.
  Components: {0} {1,3} {2} {4}

Edge (0,1) w=4:
  find(0)=0, find(1)=root of {1,3} -> different
  Unite. totalCost=7. edgesUsed=2.
  Components: {0,1,3} {2} {4}

Edge (3,4) w=4:
  find(3)=root of {0,1,3}, find(4)=4 -> different
  Unite. totalCost=11. edgesUsed=3.
  Components: {0,1,3,4} {2}

Edge (0,3) w=7:
  find(0) and find(3) -> SAME component. Skip.

Edge (0,4) w=7:
  find(0) and find(4) -> SAME component. Skip.

Edge (1,4) w=7:
  find(1) and find(4) -> SAME component. Skip.

Edge (1,2) w=9:
  find(1)=root of {0,1,3,4}, find(2)=2 -> different
  Unite. totalCost=20. edgesUsed=4 = n-1. DONE.
  Components: {0,1,2,3,4}

MST cost = 3 + 4 + 4 + 9 = 20
MST edges: (1,3), (0,1), (3,4), (1,2)
```

The skipped edges at weight 7 are the key to understanding Kruskal's: they were cheap,
but they connected nodes already in the same component. Adding them would create cycles
without reducing the total cost.

## Complexity Analysis

**Time: O(n^2 log n)**
- Edge generation: O(n^2) — complete graph has n*(n-1)/2 edges
- Sorting: O(n^2 log n^2) = O(n^2 log n)
- Union-Find operations: O(n^2 * alpha(n)) for processing all edges, practically O(n^2)
- Dominated by the sort

**Space: O(n^2)**
- Edge list: n*(n-1)/2 entries
- Union-Find: O(n)

## C++ Implementation: Kruskal's (Primary)

```cpp
class UnionFind {
    vector<int> parent, rank_;
    int components;
public:
    UnionFind(int n) : parent(n), rank_(n, 0), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];  // path compression (two-pass)
            x = parent[x];
        }
        return x;
    }

    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (rank_[px] < rank_[py]) swap(px, py);
        parent[py] = px;
        if (rank_[px] == rank_[py]) rank_[px]++;
        components--;
        return true;
    }

    int getComponents() const { return components; }
};

int minCostConnectPoints(vector<vector<int>>& points) {
    int n = points.size();
    if (n <= 1) return 0;

    // Generate all edges: (weight, i, j)
    vector<tuple<int,int,int>> edges;
    edges.reserve(n * (n - 1) / 2);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int dist = abs(points[i][0] - points[j][0])
                     + abs(points[i][1] - points[j][1]);
            edges.push_back({dist, i, j});
        }
    }

    // Sort by weight — this is the core of Kruskal's
    sort(edges.begin(), edges.end());

    // Greedily pick cheapest non-cycle-creating edges
    UnionFind uf(n);
    int totalCost = 0;
    int edgesUsed = 0;

    for (auto& edge : edges) {
        int w = get<0>(edge);
        int u = get<1>(edge);
        int v = get<2>(edge);

        if (uf.unite(u, v)) {
            totalCost += w;
            edgesUsed++;
            if (edgesUsed == n - 1) break;  // MST complete
        }
    }

    return totalCost;
}
```

## C++ Implementation: Prim's (Alternative)

On a **complete graph** (which this problem has), Prim's with an adjacency matrix runs
in O(n^2) — better than Kruskal's O(n^2 log n). No heap needed; just scan for the
minimum each iteration.

```cpp
int minCostConnectPoints(vector<vector<int>>& points) {
    int n = points.size();
    if (n <= 1) return 0;

    // minDist[i] = cheapest edge from i to the growing MST
    vector<int> minDist(n, INT_MAX);
    vector<bool> inMST(n, false);

    minDist[0] = 0;  // Start from point 0
    int totalCost = 0;

    for (int added = 0; added < n; added++) {
        // Find cheapest non-MST point
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!inMST[i] && (u == -1 || minDist[i] < minDist[u])) {
                u = i;
            }
        }

        inMST[u] = true;
        totalCost += minDist[u];

        // Update distances to non-MST points
        for (int v = 0; v < n; v++) {
            if (!inMST[v]) {
                int dist = abs(points[u][0] - points[v][0])
                         + abs(points[u][1] - points[v][1]);
                minDist[v] = min(minDist[v], dist);
            }
        }
    }

    return totalCost;
}
```

This avoids generating and sorting all n^2 edges. For n=1000 (the constraint), that's
~500,000 edges to sort vs. 1000 linear scans. Prim's wins on dense graphs.

## Kruskal's vs Prim's: When to Use Which

| Factor | Kruskal's | Prim's (no heap) |
|---|---|---|
| Time | O(E log E) | O(V^2) |
| Best for | Sparse graphs (E << V^2) | Dense/complete graphs (E ~ V^2) |
| Data structure | Union-Find | Simple arrays |
| Edge generation | Must generate all edges upfront | Computes distances on the fly |
| This problem (V=1000) | E=500K, sort dominates | 1000 scans of 1000, no sort |

For this problem specifically, Prim's is asymptotically better. But Kruskal's is the
pedagogically important one: it demonstrates the Union-Find + sort pattern that appears
across many graph problems.

## Connection to Minimax Path (Problem 81)

A deep graph theory result ties Kruskal's to minimax paths:

> **The minimax path between any two nodes in a graph lies entirely on the MST.**

Problem 81's Kruskal's solution exploits this: sort edges by weight, add them one by one,
and stop when source and destination are connected. The last edge added is the minimax
answer — because you've built exactly the portion of the MST needed to connect those two
nodes.

The difference:
- **This problem (121)**: Build the full MST. Sum all edge weights. Answer = total cost.
- **Problem 81**: Build partial MST. Stop at connectivity. Answer = last edge weight.

Both use the same Kruskal's skeleton. The only difference is the stopping condition and
what you extract from the result.

## Edge Cases

1. **Single point (n=1)**: Return 0 — no edges needed
2. **Two points (n=2)**: Return their Manhattan distance — one edge
3. **All same location**: Return 0 — all distances are 0
4. **Collinear points**: MST connects adjacent points along the line
