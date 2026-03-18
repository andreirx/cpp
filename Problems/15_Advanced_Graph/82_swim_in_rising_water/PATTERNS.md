# Patterns to Recognize - Swim in Rising Water

## Pattern Category
**Binary Search + BFS** or **Dijkstra Minimax**

## Recognition Triggers

1. **"Minimum time to reach"** - Minimax optimization
2. **"Can swim if elevation <= t"** - Threshold-based connectivity
3. **"Least time"** - Minimize maximum cell value on path
4. **"Water rises over time"** - Monotonic property enables binary search

## Grid-to-Graph Modeling (Shared with Problem 81)

Both problems 81 and 82 require modeling a 2D grid as a weighted graph. The grid structure
is identical — cells are nodes, 4-directional adjacency gives edges. The critical
difference is **where the cost lives**:

| | Problem 81 (Min Effort) | Problem 82 (this) |
|---|---|---|
| Cost on | **Edges** (transitions) | **Nodes** (cells) |
| Edge weight | `\|heights[a] - heights[b]\|` | `max(grid[a], grid[b])` |
| dist[source] | 0 | grid[0][0] |

This is the first decision in any grid graph problem: are you paying to **move between**
cells (edge cost) or to **be in** a cell (node cost)? Everything downstream — the
relaxation formula, the initial distance, how the Kruskal's variant generates its input —
follows from this one modeling choice.

For Kruskal's specifically, the difference is structural:
- **Problem 81**: Generate edges between adjacent cells, sort edges by weight
- **Problem 82**: Sort **cells** by elevation, add cells one by one, connect to
  already-added neighbors

## Key Insight

The answer is the minimum `t` such that we can reach the destination using only cells with elevation <= `t`. This is equivalent to finding the path where the maximum cell elevation is minimized.

Two approaches:
1. **Binary search on t**: Check if path exists with cells <= t
2. **Dijkstra minimax**: Like "Path with Minimum Effort", but cost = max(cell values) not max(edge differences)

## Approach 1: Binary Search + BFS

```cpp
bool canReach(vector<vector<int>>& grid, int maxTime) {
    int n = grid.size();
    if (grid[0][0] > maxTime) return false;

    vector<vector<bool>> visited(n, vector<bool>(n, false));
    queue<pair<int,int>> q;

    q.push({0, 0});
    visited[0][0] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == n-1 && c == n-1) return true;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < n && nc >= 0 && nc < n &&
                !visited[nr][nc] && grid[nr][nc] <= maxTime) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }
    return false;
}

int swimInWater(vector<vector<int>>& grid) {
    int n = grid.size();
    int lo = max(grid[0][0], grid[n-1][n-1]);  // Must include start and end
    int hi = n * n - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canReach(grid, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

## Approach 2: Dijkstra Minimax

```cpp
int swimInWater(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

    // Min-heap: {max_elevation_so_far, row, col}
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
                   greater<tuple<int,int,int>>> pq;

    dist[0][0] = grid[0][0];
    pq.push({grid[0][0], 0, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        auto [maxElev, r, c] = pq.top();
        pq.pop();

        if (r == n-1 && c == n-1) return maxElev;
        if (maxElev > dist[r][c]) continue;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                // New max = max(current max, neighbor's elevation)
                int newMax = max(maxElev, grid[nr][nc]);
                if (newMax < dist[nr][nc]) {
                    dist[nr][nc] = newMax;
                    pq.push({newMax, nr, nc});
                }
            }
        }
    }
    return dist[n-1][n-1];
}
```

## Comparison

| Approach | Time | Space | Notes |
|----------|------|-------|-------|
| Binary Search + BFS | O(N^2 log(N^2)) | O(N^2) | Simpler to understand |
| Dijkstra | O(N^2 log(N^2)) | O(N^2) | More direct solution |
| Union-Find | O(N^2 log(N^2)) | O(N^2) | Process cells by elevation |

## Why Dijkstra Works

- State: (max_elevation_so_far, row, col)
- "Distance" = minimum possible max elevation to reach cell
- When we pop (elev, r, c), elev is optimal for that cell
- Adding more cells can only increase max (greedy property holds)

## Difference from "Path with Minimum Effort"

| Problem | Edge Weight | Path Cost |
|---------|-------------|-----------|
| Minimum Effort | abs(height[a] - height[b]) | max of edge weights |
| Swim in Rising Water | grid[next] | max of cell values |

Both are minimax problems, but cost definition differs.

## Common Mistakes

1. **Wrong search bounds**: lo must be >= max(start, end)
2. **Not checking start cell**: If grid[0][0] > t, can't even start
3. **Confusing with edge weights**: Cost is cell value, not difference

## Interview Discussion Points

1. **Why binary search works?**
   - Monotonic property: if reachable at time t, also reachable at t+1
   - Binary search finds the threshold

2. **Which approach to choose?**
   - Binary search: More intuitive if you see the monotonic property
   - Dijkstra: More direct if you recognize minimax pattern
   - Both are O(N^2 log N^2)

3. **Union-Find approach?**
   - Sort cells by elevation
   - Add cells in order, using Union-Find
   - Stop when start and end are connected
   - Answer = elevation of last cell added

## C++11 Specific Notes

```cpp
// Access grid bounds
int n = grid.size();

// Binary search helper
int lo = std::max(grid[0][0], grid[n-1][n-1]);
int hi = n * n - 1;

// BFS queue
std::queue<std::pair<int,int>> q;

// Min-heap for Dijkstra
std::priority_queue<
    std::tuple<int, int, int>,
    std::vector<std::tuple<int, int, int>>,
    std::greater<std::tuple<int, int, int>>
> pq;
```

## Related Problems

- Path with Minimum Effort (minimax on edge weights)
- Network Delay Time (standard Dijkstra)
- Binary Search template problems
- Union-Find connectivity problems
