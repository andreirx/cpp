# Max Area of Island - Solution

## The Core Insight

Same as Number of Islands, but now we **count cells** during each traversal instead of just counting islands.

## Approach: DFS with Area Counting

### Why DFS?

Natural fit for flood fill. Each recursive call represents one cell, so return value naturally accumulates area.

### Algorithm Steps

```
1. maxArea = 0
2. For each cell (i, j):
   a. If grid[i][j] == 1:
      - area = DFS(i, j)
      - maxArea = max(maxArea, area)
3. Return maxArea

DFS(i, j) → int:
  If out of bounds OR grid[i][j] != 1: return 0
  grid[i][j] = 0  // Mark visited
  return 1 + DFS(i-1,j) + DFS(i+1,j) + DFS(i,j-1) + DFS(i,j+1)
```

### Walkthrough Example

```
Grid:
0 0 1 0 0 0 0 1 1 0 0 0 0
0 0 0 0 0 0 0 1 1 0 1 1 0
0 0 0 0 1 1 0 0 0 0 1 1 0
0 0 0 0 1 1 0 0 0 0 0 0 0

Island 1 at (0,2): area = 1
Island 2 at (0,7): area = DFS explores (0,7), (0,8), (1,7), (1,8) = 4
Island 3 at (1,10): area = DFS explores (1,10), (1,11), (2,10), (2,11) = 4
Island 4 at (2,4): area = DFS explores (2,4), (2,5), (3,4), (3,5) = 4

maxArea = 4
```

## BFS Alternative

```cpp
int bfs(int si, int sj) {
    queue<pair<int,int>> q;
    q.push({si, sj});
    grid[si][sj] = 0;
    int area = 0;

    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        area++;
        for (auto& [di, dj] : dirs) {
            int ni = i + di, nj = j + dj;
            if (valid(ni, nj) && grid[ni][nj] == 1) {
                grid[ni][nj] = 0;
                q.push({ni, nj});
            }
        }
    }
    return area;
}
```

## Complexity Analysis

**Time: O(m × n)**
- Each cell visited at most once

**Space: O(m × n)**
- DFS: recursion stack in worst case (snake-shaped island)
- BFS: queue size in worst case

## Why Return Value Works in DFS

```
DFS(cell) = 1 (this cell) + sum(DFS(neighbors))
```

This naturally computes connected component size through recursion.

## Edge Cases

1. **No islands**: Return 0
2. **Single cell island**: Return 1
3. **Entire grid is one island**: Return m × n
4. **Multiple islands same size**: Return any of them (just the max value)

## Optimization: Early Termination?

Unlike some problems, we can't terminate early because:
- Larger island might appear later in scan order
- Must explore entire grid

However, we could skip cells that can't improve:
```cpp
// If remaining cells < maxArea, island can't be larger
// But this rarely helps in practice
```

## Follow-up: If Grid Cannot Be Modified

```cpp
vector<vector<bool>> visited(m, vector<bool>(n, false));

int dfs(int i, int j) {
    if (out_of_bounds || grid[i][j] != 1 || visited[i][j]) return 0;
    visited[i][j] = true;
    return 1 + dfs(i-1,j) + dfs(i+1,j) + dfs(i,j-1) + dfs(i,j+1);
}
```

Adds O(m × n) space but preserves original grid.

## Comparison: Number of Islands vs Max Area

| Aspect | Number of Islands | Max Area of Island |
|--------|-------------------|-------------------|
| Main loop action | count++ | area = DFS(); max |
| DFS return | void | int (area) |
| Final answer | Count | Max area |
| DFS purpose | Mark visited | Count and mark |
