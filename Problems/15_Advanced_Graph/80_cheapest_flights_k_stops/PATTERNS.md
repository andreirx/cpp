# Patterns to Recognize - Cheapest Flights Within K Stops

## Pattern Category
**Bellman-Ford with Edge Count Limit**

## Recognition Triggers

1. **"At most K stops"** - Constraint on path length
2. **"Cheapest path"** - Still shortest path, but constrained
3. **"K edges"** - Bellman-Ford processes one more edge per iteration
4. **Dijkstra won't work** - Greedy approach fails with constraints

## Key Insight

Bellman-Ford naturally processes paths by increasing edge count:
- After i iterations, shortest paths using at most i edges are found
- K stops = K+1 edges (src -> stop1 -> stop2 -> ... -> dst)
- Run Bellman-Ford for exactly K+1 iterations

**Critical**: Standard Dijkstra fails because a costlier path with fewer stops might be needed.

## The Template

```cpp
int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
    // dist[i] = cheapest cost to reach node i
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    // K stops = K+1 edges, so K+1 iterations
    for (int i = 0; i <= k; ++i) {
        // CRITICAL: Use a copy to prevent using updates from same iteration
        vector<int> temp = dist;

        for (const auto& f : flights) {
            int u = f[0], v = f[1], w = f[2];
            if (dist[u] != INT_MAX && dist[u] + w < temp[v]) {
                temp[v] = dist[u] + w;
            }
        }

        dist = temp;
    }

    return dist[dst] == INT_MAX ? -1 : dist[dst];
}
```

## How Bellman-Ford Works

**Invariant**: After iteration i, dist[v] holds the shortest path to v using at most i+1
edges.

Each iteration passes over ALL edges, extending the frontier by one edge. Unlike
Dijkstra (which is greedy and commits to nodes), Bellman-Ford makes no commitments — it
simply propagates improvements one edge at a time.

Standard Bellman-Ford runs V-1 iterations (longest simple path in V vertices = V-1
edges). This problem truncates to K+1 iterations (K stops = K+1 edges).

**Why the temp array**: Without it, an update from edge A can propagate through edge B in
the same iteration, effectively using 2 edges in 1 iteration. The temp array enforces
that each iteration uses ONLY distances from the previous iteration, guaranteeing exactly
one new edge per iteration.

**Why Dijkstra fails**: Dijkstra is greedy by cost. It will commit to a cheaper path that
uses too many edges. A more expensive path with fewer stops might be the required answer.
Bellman-Ford sidesteps this by processing paths by edge count, not by cost.

## Why Not Dijkstra?

```
Example: src=0, dst=2, k=1
Edges: 0->1 (cost 100), 1->2 (cost 100), 0->2 (cost 500)

Dijkstra would find 0->1->2 (cost 200) first.
But if k=0, we can only use direct edges!
Dijkstra doesn't track edge count.

The fundamental issue: a MORE EXPENSIVE path might be REQUIRED
because it has fewer stops.
```

## Time & Space Complexity

| Aspect | Complexity | Reason |
|--------|------------|--------|
| Time | O(K * E) | K+1 iterations, each processes all E edges |
| Space | O(V) | Distance array |

## Why Use a Copy?

```cpp
vector<int> temp = dist;
// Update temp using dist values
dist = temp;
```

Without copy, we might use an update from the same iteration:
- Edge A updates node X
- Edge B uses updated X to update Y
- Both happen in same iteration = Y gets path with 2 edges in iteration 1

This violates the edge count invariant.

## Common Mistakes

1. **Not using temp array**: Corrupts edge count guarantee
2. **Running K iterations instead of K+1**: K stops = K+1 edges
3. **INT_MAX overflow**: Check dist[u] != INT_MAX before adding

## Alternative: Modified Dijkstra/BFS

```cpp
// State: (cost, node, stops_remaining)
// Priority by cost, but track stops separately
priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
               greater<tuple<int,int,int>>> pq;
pq.push({0, src, k + 1});

while (!pq.empty()) {
    auto [cost, u, stops] = pq.top();
    pq.pop();

    if (u == dst) return cost;
    if (stops == 0) continue;

    for (auto& [v, w] : adj[u]) {
        pq.push({cost + w, v, stops - 1});
    }
}
return -1;
```

This works but can be slower due to redundant states.

## Interview Discussion Points

1. **Why Bellman-Ford over Dijkstra?**
   - Dijkstra is greedy by cost only
   - Here we need minimum cost WITH edge constraint
   - Bellman-Ford iteration i = paths with exactly i edges

2. **Can we optimize?**
   - Early termination if dist[dst] doesn't change
   - Sparse graph: adjacency list iteration vs edge list

3. **Negative edges?**
   - Bellman-Ford handles negative edges anyway
   - This variant is already equipped

## C++11 Specific Notes

```cpp
// Use INT_MAX for infinity
// Check overflow before addition
if (dist[u] != INT_MAX && dist[u] + w < temp[v]) { ... }

// Copy vector for isolation
std::vector<int> temp = dist;  // Deep copy

// Avoid structured bindings (C++17)
int u = f[0], v = f[1], w = f[2];
```

## Related Problems

- Network Delay Time (standard Dijkstra)
- Path with Minimum Effort (Dijkstra variant)
- Bellman-Ford algorithm (foundation)
- Shortest path with exactly K edges
