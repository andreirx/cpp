# Cheapest Flights Within K Stops - Solution

## The Core Insight

Use Bellman-Ford with K+1 iterations. Each iteration extends paths by one edge. K stops = K+1 edges. Must use a temporary array to prevent using updates from the same iteration (which would add multiple edges in one round).

## Why Not Dijkstra?

```
Standard Dijkstra extracts minimum cost node and marks it final.

Problem: A path with higher cost but fewer stops might be required.

Example:
  0 --100-> 1 --100-> 2
  0 --------500-----> 2

With k=0 (no stops):
- Dijkstra finds 0->1->2 (cost 200) first
- But only 0->2 (cost 500) is valid with k=0

Dijkstra commits to minimum cost without considering stop count.
```

## Algorithm Steps

```
1. Initialize dist[src] = 0, others = infinity
2. Repeat K+1 times (K stops = K+1 edges):
   a. Create temp copy of dist
   b. For each edge (u, v, w):
      - If dist[u] + w < temp[v], update temp[v]
   c. dist = temp
3. Return dist[dst] or -1 if unreachable
```

## Why Temp Array is Critical

```
Without temp array (wrong):
  Iteration 1:
    Process edge 0->1: dist[1] = 100
    Process edge 1->2: dist[2] = dist[1] + 100 = 200  // Uses updated dist[1]!

  Problem: We used 2 edges in 1 iteration!

With temp array (correct):
  Iteration 1:
    Process edge 0->1: temp[1] = dist[0] + 100 = 100
    Process edge 1->2: temp[2] = dist[1] + 100 = INF + 100 = no update

  Correct: Only 1-edge paths after iteration 1
```

## Walkthrough Example

```
n=4, flights=[[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]]
src=0, dst=3, k=1

Initial: dist = [0, INF, INF, INF]

Iteration 0 (1 edge):
  temp = [0, INF, INF, INF]
  0->1: temp[1] = 0 + 100 = 100
  1->2: dist[1]=INF, skip
  2->0: dist[2]=INF, skip
  1->3: dist[1]=INF, skip
  2->3: dist[2]=INF, skip
  dist = [0, 100, INF, INF]

Iteration 1 (2 edges):
  temp = [0, 100, INF, INF]
  0->1: temp[1] = min(100, 0+100) = 100 (no change)
  1->2: temp[2] = dist[1] + 100 = 200
  2->0: dist[2]=INF, skip
  1->3: temp[3] = dist[1] + 600 = 700
  2->3: dist[2]=INF, skip
  dist = [0, 100, 200, 700]

k=1, so we stop after 2 iterations (K+1 = 2 edges max)

Answer: dist[3] = 700
```

## Complexity Analysis

**Time: O(K * E)**
- K+1 iterations
- Each iteration processes all E edges
- Total: O((K+1) * E) = O(K * E)

**Space: O(V)**
- Distance array: O(V)
- Temp array: O(V)

## C++ Implementation

```cpp
int findCheapestPrice(int n, vector<vector<int>>& flights,
                      int src, int dst, int k) {
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    // K stops = K+1 edges
    for (int i = 0; i <= k; ++i) {
        vector<int> temp = dist;  // CRITICAL: copy for isolation

        for (const auto& f : flights) {
            int u = f[0], v = f[1], w = f[2];
            // Check INT_MAX to prevent overflow
            if (dist[u] != INT_MAX && dist[u] + w < temp[v]) {
                temp[v] = dist[u] + w;
            }
        }

        dist = temp;
    }

    return dist[dst] == INT_MAX ? -1 : dist[dst];
}
```

## Edge Cases

1. **k=0**: Only direct flights valid
2. **No path within K stops**: Return -1
3. **dst unreachable at all**: Return -1
4. **src == dst**: Return 0 (usually not tested due to constraints)

## Alternative: Modified BFS/Dijkstra

Track state as (cost, node, stops_remaining):

```cpp
// Priority queue: {cost, node, stops_left}
pq.push({0, src, k + 1});

while (!pq.empty()) {
    auto [cost, u, stops] = pq.top();
    pq.pop();

    if (u == dst) return cost;
    if (stops == 0) continue;

    for (auto& [v, w] : adj[u]) {
        // May push same (v, stops-1) multiple times
        // Prune with dist[v][stops-1] if needed
        pq.push({cost + w, v, stops - 1});
    }
}
return -1;
```

This can be slower due to exponential states in worst case.

## Comparison

| Approach | Time | Space | Notes |
|----------|------|-------|-------|
| Bellman-Ford | O(K * E) | O(V) | Simple, reliable |
| Modified Dijkstra | O(K * E * log(KE)) | O(K * V) | Heap overhead |
| BFS | O(K * V * E) | O(K * V) | No pruning |

Bellman-Ford is typically best for this problem.
