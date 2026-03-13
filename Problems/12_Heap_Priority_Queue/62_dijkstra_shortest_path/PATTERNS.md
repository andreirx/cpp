# Patterns to Recognize - Dijkstra's Shortest Path

## Pattern Category
**Min-Heap + Greedy Relaxation**

## Recognition Triggers

1. **"Shortest path"** - Path optimization
2. **"Weighted graph"** - Edges have costs
3. **"Non-negative weights"** - Dijkstra requirement
4. **"Single source"** - From one node to all others

## Key Insight

Greedily process the node with smallest known distance.
When we pop a node from min-heap, we've found its shortest path.

## The Template

```cpp
vector<int> dijkstra(int n, vector<vector<pair<int,int>>>& adj, int src) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});  // {distance, node}

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;  // Skip outdated entries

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

## Why Min-Heap?

- Need to always process the closest unvisited node
- Without heap: O(V) to find minimum each time → O(V²)
- With heap: O(log V) to find minimum → O((V + E) log V)

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Min-Heap | O((V + E) log V) | O(V + E) |
| Array (no heap) | O(V²) | O(V) |
| Fibonacci Heap | O(E + V log V) | O(V) |

## Why Skip Outdated Entries?

```cpp
if (d > dist[u]) continue;
```

We may push multiple entries for the same node (with different distances).
When we pop an entry, if its distance is worse than what we already know,
skip it - we've already processed this node with a better path.

## Common Mistakes

1. **Using with negative weights**: Dijkstra fails! Use Bellman-Ford
2. **Forgetting to skip outdated entries**: Causes incorrect results or TLE
3. **Min-heap vs max-heap**: Use `greater<>` for min-heap in C++

## Reconstructing the Path

```cpp
vector<int> parent(n, -1);
// In relaxation:
if (dist[u] + w < dist[v]) {
    dist[v] = dist[u] + w;
    parent[v] = u;  // Track predecessor
    pq.push({dist[v], v});
}

// Backtrack from target to source using parent[]
```

## Interview Discussion Points

1. **Why not BFS for weighted graphs?**
   - BFS finds shortest path by edge count, not weight
   - Dijkstra accounts for edge weights
   - BFS = Dijkstra with all weights = 1

2. **Why non-negative weights only?**
   - Greedy assumption: once processed, a node's distance is final
   - Negative edge could provide shorter path later
   - Counterexample: A→B (1), A→C (2), C→B (-5) → B should be -3, not 1

3. **Dijkstra vs A*?**
   - A* adds heuristic to guide search toward goal
   - Dijkstra explores uniformly in all directions
   - A* is faster for single-target queries with good heuristic

4. **Practical relevance:**
   - Pathfinding in vector graphics (Illustrator)
   - Network latency optimization (Creative Cloud)
   - Resource loading optimization

## C++11 Specific Notes

```cpp
#include <queue>
#include <vector>
#include <utility>  // std::pair
#include <climits>  // INT_MAX

// Min-heap with pair<int, int>
std::priority_queue<
    std::pair<int, int>,
    std::vector<std::pair<int, int>>,
    std::greater<std::pair<int, int>>
> pq;

// Adjacency list with weights
std::vector<std::vector<std::pair<int, int>>> adj(n);
// adj[u] contains pairs of {neighbor, weight}

// Structured bindings (C++17, use .first/.second for C++11)
// C++17: auto [d, u] = pq.top();
// C++11:
int d = pq.top().first;
int u = pq.top().second;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Min-Heap** | `priority_queue<pair, vector, greater>` | O(log V) extract-min |
| **Distance** | `vector<int>` | O(1) lookup/update |
| **Adjacency** | `vector<vector<pair<int,int>>>` | Weighted edge list |
| **Infinity** | `INT_MAX` | Initial distances |

## Related Problems

- Network Delay Time (LeetCode 743)
- Path with Minimum Effort
- Cheapest Flights Within K Stops
- Swim in Rising Water
