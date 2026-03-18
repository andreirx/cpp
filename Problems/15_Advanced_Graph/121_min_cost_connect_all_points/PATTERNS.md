# Patterns to Recognize - Min Cost to Connect All Points

## Pattern Category
**Minimum Spanning Tree (Kruskal's Algorithm)**

## Recognition Triggers

1. **"Connect all nodes with minimum cost"** — MST by definition
2. **"Minimum total edge weight spanning all vertices"** — MST
3. **"Complete graph"** (every node can connect to every other) — common MST setup
4. **"Exactly one path between any two nodes"** — tree property (n-1 edges, no cycles)
5. **Manhattan/Euclidean distance as edge weight** — geometric MST

## Core Insight

This is a complete graph where every pair of points has an edge weighted by Manhattan
distance. Selecting n-1 edges to connect all points with minimum total cost = MST.

Kruskal's approach: sort all edges, greedily pick the cheapest that doesn't create a
cycle. Union-Find detects cycles in near-constant time.

## The Template

```cpp
int minCostConnectPoints(vector<vector<int>>& points) {
    int n = points.size();

    // 1. Generate all edges
    vector<tuple<int,int,int>> edges;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            edges.push_back({manhattanDist(i,j), i, j});

    // 2. Sort by weight
    sort(edges.begin(), edges.end());

    // 3. Kruskal's with Union-Find
    UnionFind uf(n);
    int cost = 0, used = 0;

    for (auto& [w, u, v] : edges) {
        if (uf.unite(u, v)) {
            cost += w;
            if (++used == n - 1) break;
        }
    }
    return cost;
}
```

## Kruskal's Anatomy

```
Sort edges by weight
For each edge (lightest first):
    if endpoints in different components:    <-- Union-Find: find()
        merge components                     <-- Union-Find: unite()
        add edge weight to total cost
        if n-1 edges used: done              <-- MST is complete
    else:
        skip (would create cycle)
```

Three moving parts:
1. **Sort** — determines the greedy order
2. **Union-Find** — tracks connected components, detects cycles
3. **Early termination** — MST has exactly n-1 edges

## Why Greedy Works: Cut Property

For any partition of vertices into two sets, the cheapest edge crossing the partition is
in some MST. Kruskal's processes edges lightest-first. When it picks an edge connecting
two different components, that edge is the cheapest crossing the cut between those
components. The cut property guarantees it belongs to an MST.

## Time & Space

| Aspect | Kruskal's | Prim's (no heap) |
|--------|-----------|------------------|
| Time | O(E log E) | O(V^2) |
| Space | O(E) for edge list | O(V) |
| This problem | O(n^2 log n) | O(n^2) |

For complete graphs (E = V^2), Prim's without a heap is asymptotically better. Mention
Prim's as the optimization if the interviewer asks about dense graphs.

## Common Mistakes

1. **Generating duplicate edges**: Loop `j = i+1`, not `j = 0`
2. **Forgetting early termination**: MST has n-1 edges; don't process remaining edges
3. **Off-by-one in Union-Find sizing**: Points are 0-indexed here (unlike problem 86)
4. **Using Prim's with heap on complete graph**: O(E log V) = O(n^2 log n), same as
   Kruskal's. Use Prim's with adjacency matrix scan for O(n^2)

## Edge Cases

1. **n=1**: No edges, return 0
2. **n=2**: One edge, return Manhattan distance
3. **All same point**: All distances 0, return 0

## MST Family of Problems

| Problem | What changes | Key difference |
|---|---|---|
| This (121) | Build full MST, sum weights | Standard Kruskal's |
| Problem 81 (minimax) | Partial MST, last edge weight | Stop at source-dest connectivity |
| Problem 86 (redundant) | Detect cycle during build | Return the cycle-creating edge |

All three use Union-Find. The skeleton is the same. What differs is:
- What you're building toward (full MST vs partial connectivity vs cycle detection)
- What you extract (sum vs single edge weight vs the edge itself)

## Interview Tips

- State upfront: "This is MST on a complete graph. I'll use Kruskal's."
- Mention the edge count: n*(n-1)/2 for n points
- If asked about optimization: "On a complete graph, Prim's without a heap gives O(n^2)
  since we avoid sorting n^2 edges."
- If asked about the MST-minimax connection: "The minimax path between any two nodes
  lies on the MST — this is why Kruskal's also solves bottleneck path problems."

## Related Problems

- Problem 86: Redundant Connection (Union-Find cycle detection — the core data structure)
- Problem 81: Path with Minimum Effort (Kruskal's for minimax — MST connection)
- Problem 85: Number of Connected Components (Union-Find for component counting)
- Problem 88: Accounts Merge (Union-Find on non-numeric keys)
- LC 1135: Connecting Cities With Minimum Cost (direct MST, not complete graph)
