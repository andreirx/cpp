# Swim in Rising Water - Solution

## The Core Insight

Find the minimum time `t` such that a path exists from (0,0) to (n-1,n-1) using only cells with elevation <= t. This is equivalent to minimizing the maximum cell value on any path.

## Approach 1: Binary Search + BFS

Use binary search on the answer `t`. For each candidate `t`, use BFS to check if a valid path exists.

### Algorithm Steps

```
1. Set lo = max(grid[0][0], grid[n-1][n-1])  // Must include endpoints
2. Set hi = n*n - 1  // Maximum possible elevation
3. Binary search:
   a. mid = (lo + hi) / 2
   b. If canReach(mid): hi = mid
   c. Else: lo = mid + 1
4. Return lo
```

### BFS Check

```
canReach(maxTime):
  1. If grid[0][0] > maxTime, return false
  2. BFS from (0,0)
  3. Only visit cells with elevation <= maxTime
  4. Return true if we reach (n-1, n-1)
```

### Complexity

- Binary search: O(log(N^2)) = O(log N) iterations
- BFS per iteration: O(N^2)
- Total: O(N^2 log N)

## Approach 2: Dijkstra Minimax

Track the maximum elevation seen so far. Use min-heap to process cells in order of minimum possible max-elevation.

### Algorithm Steps

```
1. dist[0][0] = grid[0][0]
2. Min-heap with (max_elev_so_far, row, col)
3. Push (grid[0][0], 0, 0)
4. While heap not empty:
   a. Pop (maxElev, r, c)
   b. If (r,c) is destination, return maxElev
   c. Skip if maxElev > dist[r][c]
   d. For each neighbor (nr, nc):
      - newMax = max(maxElev, grid[nr][nc])
      - If newMax < dist[nr][nc], update and push
```

### Complexity

- Each cell processed once (with pruning)
- Heap operations: O(log(N^2))
- Total: O(N^2 log N)

## Walkthrough Example

```
grid = [[0,2],
        [1,3]]

Binary Search Approach:
  lo = max(grid[0][0], grid[1][1]) = max(0, 3) = 3
  hi = 4 - 1 = 3

  lo == hi, so answer = 3

Dijkstra Approach:
  dist = [[0, INF],
          [INF, INF]]
  pq = [(0, 0, 0)]

  Pop (0, 0, 0):
    -> (0,1): newMax = max(0, 2) = 2, dist[0][1] = 2
    -> (1,0): newMax = max(0, 1) = 1, dist[1][0] = 1
    pq = [(1, 1, 0), (2, 0, 1)]

  Pop (1, 1, 0):
    -> (0,0): skip, already processed
    -> (1,1): newMax = max(1, 3) = 3, dist[1][1] = 3
    pq = [(2, 0, 1), (3, 1, 1)]

  Pop (2, 0, 1):
    -> (0,0): skip
    -> (1,1): 3 == dist[1][1], no improvement
    pq = [(3, 1, 1)]

  Pop (3, 1, 1):
    (1,1) is destination! Return 3.
```

## C++ Implementation (Binary Search + BFS)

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
        int r = q.front().first;
        int c = q.front().second;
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
    int lo = max(grid[0][0], grid[n-1][n-1]);
    int hi = n * n - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canReach(grid, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

## C++ Implementation (Dijkstra)

```cpp
int swimInWater(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
                   greater<tuple<int,int,int>>> pq;

    dist[0][0] = grid[0][0];
    pq.push({grid[0][0], 0, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        int maxElev = get<0>(pq.top());
        int r = get<1>(pq.top());
        int c = get<2>(pq.top());
        pq.pop();

        if (r == n-1 && c == n-1) return maxElev;
        if (maxElev > dist[r][c]) continue;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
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

## Edge Cases

1. **1x1 grid**: Answer = grid[0][0] (just the start cell)
2. **Start or end is highest**: Answer >= max(start, end)
3. **All same values**: Answer = that value
