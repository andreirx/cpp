# Patterns to Recognize - Network Delay Time

## Pattern Category
**Dijkstra + Max of Shortest Paths**

## Recognition Triggers

1. **"Network delay"** - Signal propagation, shortest paths
2. **"Time for all nodes"** - Need max of all shortest paths
3. **"Weighted directed graph"** - Dijkstra applies
4. **"Non-negative weights"** - Dijkstra requirement satisfied

## Key Insight

This is Dijkstra's algorithm with a twist: instead of returning shortest path to one node, compute shortest paths to ALL nodes, then return the maximum. The "network delay" is the time until the LAST node receives the signal.

## The Template

```cpp
int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    // Build adjacency list (1-indexed nodes)
    vector<vector<pair<int,int>>> adj(n + 1);
    for (auto& t : times) {
        adj[t[0]].push_back({t[1], t[2]});
    }

    // Dijkstra from source k
    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    // Find maximum distance (ignore index 0)
    int maxDist = 0;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] == INT_MAX) return -1;
        maxDist = max(maxDist, dist[i]);
    }

    return maxDist;
}
```

## Why Dijkstra?

- Single-source shortest paths to all nodes
- Non-negative edge weights
- After Dijkstra, dist[v] = shortest time from source to v
- Max of dist[] = time until last node receives signal

## How Dijkstra's Greedy Property Works

When you pop (distance, node) from the min-heap, that distance is final. Proof: any
alternative path goes through an unvisited node with distance >= current (heap ordering),
then adds non-negative edges. The total can only be >= current distance.

Three consequences:
1. Each node is finalized exactly once
2. The `if (d > dist[u]) continue` check ("lazy deletion") safely skips stale heap entries
3. The algorithm terminates after at most V pops (one per node)

This greedy property is what Problems 81 and 82 modify. They replace the sum operator
with max, and the property still holds because max is also monotone (extending a path
never reduces the max).

## Time & Space Complexity

| Aspect | Complexity | Reason |
|--------|------------|--------|
| Time | O((V + E) log V) | Dijkstra with binary heap |
| Space | O(V + E) | Adjacency list + distance array |

## Why Max of Distances?

```
Signal propagates in parallel along all paths.
Time for node v = shortest path from source to v.
All nodes reached = max over all shortest paths.
```

## Common Mistakes

1. **0-indexed vs 1-indexed**: Problem uses 1-indexed nodes
2. **Forgetting unreachable check**: Must return -1 if any node unreachable
3. **Source handling**: Source node has distance 0, not INT_MAX

## Edge Cases

1. Single node (k = 1, n = 1): Answer is 0
2. No edges: Only source reachable, return -1 if n > 1
3. Disconnected graph: Return -1

## Interview Discussion Points

1. **Why not BFS?**
   - BFS works for unweighted graphs (hop count)
   - Here we have weighted edges (travel times)
   - Must use Dijkstra for weighted shortest paths

2. **Why not Bellman-Ford?**
   - Dijkstra is faster: O((V+E) log V) vs O(VE)
   - No negative edges, so Dijkstra correctness holds

3. **Optimization for dense graphs?**
   - If E ~ V^2, simple O(V^2) Dijkstra without heap may be competitive
   - Heap overhead constant can matter

## C++11 Specific Notes

```cpp
// 1-indexed adjacency list
std::vector<std::vector<std::pair<int,int>>> adj(n + 1);

// Min-heap: smaller distance = higher priority
std::priority_queue<
    std::pair<int, int>,
    std::vector<std::pair<int, int>>,
    std::greater<std::pair<int, int>>
> pq;

// Iterate from 1 to n inclusive for 1-indexed nodes
for (int i = 1; i <= n; ++i) { ... }
```

## Related Problems

- Dijkstra's Shortest Path (foundation)
- Cheapest Flights Within K Stops (constrained Dijkstra)
- Path with Minimum Effort (modified cost function)
- Swim in Rising Water (Dijkstra variant)
