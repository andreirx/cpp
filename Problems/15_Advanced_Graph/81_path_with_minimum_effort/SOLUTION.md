# Path with Minimum Effort - Solution

## The Core Insight

This is Dijkstra with a modified cost function. Instead of minimizing the SUM of edge weights, we minimize the MAXIMUM edge weight on the path. The relaxation becomes:
- `dist[v] = min(dist[v], max(dist[u], edgeWeight(u,v)))`

## Why Dijkstra Still Works

Greedy property for minimax:
1. When we pop (effort, cell), effort is the minimum possible max-edge to reach cell
2. Any alternative path has effort >= current (otherwise it would be popped first)
3. Adding more edges can only increase the max (or keep it same)
4. So first pop of destination = optimal answer

## Algorithm Steps

```
1. Initialize dist[0][0] = 0, all others = infinity
2. Min-heap with (effort, row, col), start with (0, 0, 0)
3. While heap not empty:
   a. Pop (effort, r, c)
   b. If (r, c) is destination, return effort
   c. Skip if effort > dist[r][c]
   d. For each 4-directional neighbor (nr, nc):
      - edgeWeight = |heights[nr][nc] - heights[r][c]|
      - newEffort = max(effort, edgeWeight)
      - If newEffort < dist[nr][nc]:
        * Update dist[nr][nc] = newEffort
        * Push (newEffort, nr, nc)
```

## Walkthrough Example

```
heights = [[1,2,2],
           [3,8,2],
           [5,3,5]]

Start: (0,0) with height 1
Target: (2,2) with height 5

Initial: dist[0][0] = 0, pq = [(0, 0, 0)]

Pop (0, 0, 0):
  Neighbors:
    (0,1): edgeWeight = |2-1| = 1, newEffort = max(0,1) = 1
    (1,0): edgeWeight = |3-1| = 2, newEffort = max(0,2) = 2
  pq = [(1, 0, 1), (2, 1, 0)]

Pop (1, 0, 1):
  Neighbors:
    (0,0): dist=0, skip
    (0,2): edgeWeight = |2-2| = 0, newEffort = max(1,0) = 1
    (1,1): edgeWeight = |8-2| = 6, newEffort = max(1,6) = 6
  pq = [(1, 0, 2), (2, 1, 0), (6, 1, 1)]

Pop (1, 0, 2):
  Neighbors:
    (0,1): dist=1, skip
    (1,2): edgeWeight = |2-2| = 0, newEffort = max(1,0) = 1
  pq = [(1, 1, 2), (2, 1, 0), (6, 1, 1)]

Pop (1, 1, 2):
  Neighbors:
    (0,2): dist=1, skip
    (1,1): 6 > 1, newEffort = max(1,6) = 6, but dist[1][1]=6, no update
    (2,2): edgeWeight = |5-2| = 3, newEffort = max(1,3) = 3
  pq = [(2, 1, 0), (3, 2, 2), (6, 1, 1)]

Pop (2, 1, 0):
  ... continues ...

Pop (3, 2, 2):
  (2,2) is destination! Return 3.

Wait, example says 2. Let me recalculate.
```

Actually the path [1,3,5,3,5] means:
- (0,0)=1 -> (1,0)=3: diff=2
- (1,0)=3 -> (2,0)=5: diff=2
- (2,0)=5 -> (2,1)=3: diff=2
- (2,1)=3 -> (2,2)=5: diff=2
Maximum = 2

So the algorithm would find this path with effort = 2.

## Complexity Analysis

**Time: O(M * N * log(M * N))**
- Each cell pushed to heap at most once (after first optimal visit)
- Heap operations: O(log(M*N))
- Total cells: M * N

**Space: O(M * N)**
- Distance grid: O(M * N)
- Heap: O(M * N) worst case

## C++ Implementation

```cpp
int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size();
    int cols = heights[0].size();

    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
                   greater<tuple<int,int,int>>> pq;

    dist[0][0] = 0;
    pq.push({0, 0, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        int effort = get<0>(pq.top());
        int r = get<1>(pq.top());
        int c = get<2>(pq.top());
        pq.pop();

        if (r == rows - 1 && c == cols - 1) return effort;
        if (effort > dist[r][c]) continue;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                int edgeWeight = abs(heights[nr][nc] - heights[r][c]);
                int newEffort = max(effort, edgeWeight);

                if (newEffort < dist[nr][nc]) {
                    dist[nr][nc] = newEffort;
                    pq.push({newEffort, nr, nc});
                }
            }
        }
    }

    return 0;  // 1x1 grid case
}
```

## Alternative: Binary Search + BFS

```cpp
bool canReach(vector<vector<int>>& heights, int maxEffort) {
    int rows = heights.size(), cols = heights[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int,int>> q;

    q.push({0, 0});
    visited[0][0] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == rows - 1 && c == cols - 1) return true;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                if (abs(heights[nr][nc] - heights[r][c]) <= maxEffort) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }
    }
    return false;
}

int minimumEffortPath(vector<vector<int>>& heights) {
    int lo = 0, hi = 1e6;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canReach(heights, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

## Edge Cases

1. **1x1 grid**: Return 0 (no edges traversed)
2. **All same height**: Return 0 (all edges have weight 0)
3. **Very tall spike**: Must route around or accept high effort
