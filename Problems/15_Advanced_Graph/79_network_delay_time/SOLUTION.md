# Network Delay Time - Solution

## The Core Insight

Run Dijkstra from the source node to compute shortest paths to ALL nodes. The answer is the maximum of these shortest paths (time until the last node receives the signal). If any node is unreachable, return -1.

## Algorithm Steps

```
1. Build adjacency list from edge list (handle 1-indexed nodes)
2. Initialize dist[k] = 0, dist[others] = infinity
3. Run Dijkstra from source k:
   - Priority queue with (distance, node)
   - Process nodes in order of increasing distance
   - Relax edges to update neighbor distances
4. After Dijkstra:
   - Check if all nodes are reachable (no INT_MAX in dist[1..n])
   - Return max(dist[1..n]) or -1 if any unreachable
```

## Walkthrough Example

```
times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2

Adjacency list:
  2 -> [(1,1), (3,1)]
  3 -> [(4,1)]

Initial: dist = [_, INF, 0, INF, INF]  (1-indexed, source=2)
         pq = [(0, 2)]

Pop (0, 2):
  -> 1: dist[1] = 0+1 = 1, push (1,1)
  -> 3: dist[3] = 0+1 = 1, push (1,3)
  dist = [_, 1, 0, 1, INF]
  pq = [(1,1), (1,3)]

Pop (1, 1):
  No outgoing edges
  dist unchanged

Pop (1, 3):
  -> 4: dist[4] = 1+1 = 2, push (2,4)
  dist = [_, 1, 0, 1, 2]

Pop (2, 4):
  No outgoing edges

Final distances: [_, 1, 0, 1, 2]
Max(1, 0, 1, 2) = 2 (node 4 is farthest)

Answer: 2
```

## Complexity Analysis

**Time: O((V + E) log V)**
- Building adjacency list: O(E)
- Dijkstra: O((V + E) log V)
- Finding max: O(V)

**Space: O(V + E)**
- Adjacency list: O(E)
- Distance array: O(V)
- Priority queue: O(V) in worst case

## C++ Implementation

```cpp
int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    // Build adjacency list (1-indexed)
    vector<vector<pair<int,int>>> adj(n + 1);
    for (const auto& t : times) {
        adj[t[0]].push_back({t[1], t[2]});
    }

    // Dijkstra
    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;

    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;  // Skip outdated

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    // Find max distance, check for unreachable
    int maxDist = 0;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] == INT_MAX) return -1;
        maxDist = max(maxDist, dist[i]);
    }

    return maxDist;
}
```

## Why Max of Distances?

Signal propagates simultaneously along all paths:
- Node 1 receives at time dist[1]
- Node 2 receives at time dist[2]
- ...
- ALL nodes received = max over all dist[i]

## Edge Cases

1. **n = 1**: Source is only node, answer = 0
2. **No edges from source**: Return -1 if n > 1
3. **Disconnected components**: Return -1
4. **Self-loops**: Don't affect shortest paths (same source/target)

## Alternative Approaches

### Bellman-Ford
```cpp
// O(VE) - slower but handles negative weights
vector<int> dist(n + 1, INT_MAX);
dist[k] = 0;
for (int i = 0; i < n - 1; ++i) {
    for (auto& t : times) {
        int u = t[0], v = t[1], w = t[2];
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
        }
    }
}
```

### BFS (Only for unweighted)
Would only work if all edge weights were 1.

## Common Bugs

1. **0-indexed mistake**: Nodes are 1 to n, not 0 to n-1
2. **INT_MAX overflow**: dist[u] + w can overflow if dist[u] = INT_MAX
3. **Missing source check**: Ensure dist[k] = 0 before Dijkstra
4. **Wrong comparator**: Must be greater<> for min-heap
