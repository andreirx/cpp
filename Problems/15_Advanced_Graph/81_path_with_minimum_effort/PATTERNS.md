# Patterns to Recognize - Path with Minimum Effort

## Pattern Category
**Dijkstra with Modified Cost Function (Minimax)**

## Recognition Triggers

1. **"Minimum of maximum"** - Minimax optimization
2. **"Maximum difference along path"** - Not sum, but max of edges
3. **"Grid traversal with cost"** - 4-directional movement
4. **"Effort = max edge weight"** - Bottleneck path problem

## Grid-to-Graph Modeling (Shared with Problem 82)

Both problems 81 and 82 require modeling a 2D grid as a weighted graph. The grid structure
is identical — cells are nodes, 4-directional adjacency gives edges. The critical
difference is **where the cost lives**:

| | Problem 81 (this) | Problem 82 (Swim) |
|---|---|---|
| Cost on | **Edges** (transitions) | **Nodes** (cells) |
| Edge weight | `\|heights[a] - heights[b]\|` | `max(grid[a], grid[b])` |
| dist[source] | 0 | grid[0][0] |

This is the first decision in any grid graph problem: are you paying to **move between**
cells (edge cost) or to **be in** a cell (node cost)? Everything downstream — the
relaxation formula, the initial distance, how Kruskal's generates its edge list — follows
from this one modeling choice.

## Key Insight

Standard Dijkstra minimizes sum of edge weights. Here we minimize the MAXIMUM edge weight. The modification:
- Instead of: `dist[v] = min(dist[v], dist[u] + weight(u,v))`
- Use: `dist[v] = min(dist[v], max(dist[u], weight(u,v)))`

The "distance" to a cell is the minimum possible maximum edge weight to reach it.

## The Template

```cpp
int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size();
    int cols = heights[0].size();

    // dist[r][c] = minimum effort to reach (r,c)
    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));

    // Min-heap: {effort, row, col}
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
                   greater<tuple<int,int,int>>> pq;

    dist[0][0] = 0;
    pq.push({0, 0, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        auto [effort, r, c] = pq.top();
        pq.pop();

        if (r == rows - 1 && c == cols - 1) return effort;
        if (effort > dist[r][c]) continue;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                // Edge weight = |heights[nr][nc] - heights[r][c]|
                int edgeWeight = abs(heights[nr][nc] - heights[r][c]);

                // New effort = max of effort so far and this edge
                int newEffort = max(effort, edgeWeight);

                if (newEffort < dist[nr][nc]) {
                    dist[nr][nc] = newEffort;
                    pq.push({newEffort, nr, nc});
                }
            }
        }
    }

    return dist[rows-1][cols-1];
}
```

## Why Dijkstra Still Works?

Standard Dijkstra property: When we pop a node, its distance is final.

With max instead of sum:
- When we pop (effort, r, c), we've found the minimum possible maximum edge
- Any other path to (r,c) has effort >= current effort (heap property)
- Taking max with more edges can only increase effort

The greedy property still holds for minimax!

## Time & Space Complexity

| Aspect | Complexity | Reason |
|--------|------------|--------|
| Time | O(M * N * log(M*N)) | Each cell pushed at most once (with pruning) |
| Space | O(M * N) | Distance grid + heap |

## Alternative: Binary Search + BFS

```cpp
bool canReach(int maxEffort, vector<vector<int>>& heights) {
    // BFS/DFS: can we reach end using only edges with weight <= maxEffort?
    // If yes, maxEffort is achievable
}

int minimumEffortPath(vector<vector<int>>& heights) {
    int lo = 0, hi = 1e6;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canReach(mid, heights)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

Time: O(M * N * log(MAX_HEIGHT))

## Common Mistakes

1. **Using sum instead of max**: This is minimax, not shortest path
2. **Forgetting early termination**: Can return when destination is popped
3. **Wrong edge weight**: It's |heights[new] - heights[current]|

## Edge Cases

1. **1x1 grid**: Answer is 0 (no edges traversed)
2. **Flat grid**: All same heights, answer is 0
3. **Spike**: One cell much higher, path must avoid or accept high effort

## Interview Discussion Points

1. **Why Dijkstra and not BFS?**
   - BFS finds shortest path by edge count
   - We need minimum by a different metric (max edge weight)
   - Dijkstra handles arbitrary edge weights

2. **Binary search alternative?**
   - Binary search on answer: can we reach with effort <= X?
   - BFS/DFS to check reachability with limited effort
   - O(MN log(MAX)) vs O(MN log(MN))

3. **Union-Find approach?**
   - Sort all edges by weight
   - Add edges in order until (0,0) and (n-1,m-1) connected
   - Answer = weight of last edge added (Kruskal-like)

## C++11 Specific Notes

```cpp
// Direction arrays for 4 neighbors
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// Min-heap with tuple (C++11 needs explicit types)
std::priority_queue<
    std::tuple<int, int, int>,
    std::vector<std::tuple<int, int, int>>,
    std::greater<std::tuple<int, int, int>>
> pq;

// Access tuple elements (C++11)
int effort = std::get<0>(pq.top());
int r = std::get<1>(pq.top());
int c = std::get<2>(pq.top());

// Absolute value
int diff = std::abs(heights[nr][nc] - heights[r][c]);
```

## Cross-References: The Union-Find / MST Arc

This problem connects to two other problems in the set through Kruskal's and Union-Find:

| Problem | What it teaches | Shared structure |
|---|---|---|
| **86 (Redundant Connection)** | Pure Union-Find | The data structure itself — find, unite, cycle detection |
| **This (81)** | Kruskal's for minimax | Sort edges, add via Union-Find, stop at source-dest connectivity |
| **121 (Min Cost Connect Points)** | Kruskal's for MST | Sort edges, add via Union-Find, stop when all nodes connected |

The Kruskal's skeleton is identical in problems 81 and 121. The differences:
- **81**: Stop when source and destination are connected. Extract last edge weight.
- **121**: Stop when all nodes are connected. Extract sum of all edge weights.

Both rely on the theorem: **the minimax path between any two nodes lies on the MST**.
Problem 81's Kruskal's solution builds the MST incrementally and stops early. Problem 121
builds the full MST.

## Related Problems

- Network Delay Time (standard Dijkstra)
- Swim in Rising Water (similar minimax, binary search variant)
- Path with Maximum Probability (Dijkstra with multiplication)
- Minimum Cost to Make at Least One Valid Path
- Problem 86: Redundant Connection (Union-Find — the engine inside Kruskal's)
- Problem 121: Min Cost to Connect All Points (Kruskal's for full MST)
