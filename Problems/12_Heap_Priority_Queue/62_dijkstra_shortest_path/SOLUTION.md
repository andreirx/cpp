# Dijkstra's Shortest Path - Solution

## The Core Insight

Greedily process the unvisited vertex with smallest known distance. Update neighbors' distances. Priority queue enables efficient extraction of minimum.

## Algorithm Steps

```
1. Initialize distances: dist[source] = 0, dist[others] = infinity
2. Priority queue with (distance, vertex), start with (0, source)
3. While queue not empty:
   a. Extract (d, u) with minimum distance
   b. If d > dist[u]: skip (outdated entry)
   c. For each neighbor v of u:
      - If dist[u] + weight(u,v) < dist[v]:
        * Update dist[v]
        * Push (dist[v], v) to queue
4. Return dist array
```

## Walkthrough Example

```
Graph:
    1 --4-- 2
    |      /|
    2    1  3
    |  /    |
    3 --5-- 4

Source: 1

Initial: dist = [0, ∞, ∞, ∞], pq = [(0,1)]

Pop (0,1): process neighbors
  → 2: dist[2] = 0+4 = 4, push (4,2)
  → 3: dist[3] = 0+2 = 2, push (2,3)
  pq = [(2,3), (4,2)]

Pop (2,3): process neighbors
  → 2: 2+1=3 < 4, update dist[2]=3, push (3,2)
  → 4: dist[4] = 2+5 = 7, push (7,4)
  pq = [(3,2), (4,2), (7,4)]

Pop (3,2): process neighbors
  → 4: 3+3=6 < 7, update dist[4]=6, push (6,4)
  pq = [(4,2), (6,4), (7,4)]

Pop (4,2): d=4 > dist[2]=3, skip (outdated)

Pop (6,4): already processed effectively

Pop (7,4): d=7 > dist[4]=6, skip

Final: dist = [0, 4, 3, 2, 6]
       But wait, dist[2]=3 not 4
```

Let me redo:
```
Final: dist = {1:0, 2:3, 3:2, 4:6}
Path 1→2: 1→3→2 (cost 3)
Path 1→3: 1→3 (cost 2)
Path 1→4: 1→3→2→4 (cost 6)
```

## Complexity Analysis

**Time: O((V + E) log V)**
- Each vertex extracted once: O(V log V)
- Each edge examined once, possibly pushing to heap: O(E log V)

**Space: O(V + E)** for graph + O(V) for heap

## C++ Implementation

```cpp
vector<int> dijkstra(int n, vector<vector<pair<int,int>>>& adj, int src) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        if (d > dist[u]) continue;  // Outdated entry

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}
```

## Why Skip Outdated Entries?

Without a decrease-key operation, we push new entries instead of updating. Multiple entries for same vertex may exist. Only process the one with minimum distance.

## Why Dijkstra Doesn't Work with Negative Edges

```
A --1--> B --(-2)--> C
|                    ↑
+--------3-----------+

From A: dist[B]=1, dist[C]=3
Process B: dist[C] = 1+(-2) = -1 < 3, update

But if C was processed before B with dist[C]=3,
we'd miss the better path through B.
```

Use Bellman-Ford for negative edges.

## Edge Cases

1. **Disconnected graph**: Some dist remain infinity
2. **Single vertex**: dist[0] = 0
3. **Self-loop**: Ignored (doesn't improve distance)
4. **Parallel edges**: Take minimum weight

## Variants

### Single Source to Single Target
```cpp
if (u == target) return dist[target];
```

Early termination when target is popped.

### Reconstruct Path
```cpp
vector<int> parent(n, -1);
// When updating: parent[v] = u;
// Backtrack from target to source using parent
```

## Related Algorithms

| Algorithm | Use Case |
|-----------|----------|
| Dijkstra | Non-negative weights |
| Bellman-Ford | Negative weights (no negative cycles) |
| Floyd-Warshall | All-pairs shortest paths |
| A* | Heuristic-guided (games, maps) |
