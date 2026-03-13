# Number of Islands - Solution

## The Core Insight

Each island is a **connected component** of '1's. Count connected components by starting a traversal from each unvisited '1', marking all reachable '1's as visited.

## Approach 1: DFS (Recursive Flood Fill)

### Why It Works

When we find a '1', explore all connected '1's (4-directionally adjacent) and mark them visited. Each time we start a new exploration, we've found a new island.

### Algorithm Steps

```
1. count = 0
2. For each cell (i, j):
   a. If grid[i][j] == '1':
      - count++
      - DFS(i, j) to mark entire island visited
3. Return count

DFS(i, j):
  If out of bounds OR grid[i][j] != '1': return
  grid[i][j] = '0'  // Mark visited (sink the land)
  DFS(i-1, j)  // up
  DFS(i+1, j)  // down
  DFS(i, j-1)  // left
  DFS(i, j+1)  // right
```

### Walkthrough Example

```
Grid:
1 1 0 0 0
1 1 0 0 0
0 0 1 0 0
0 0 0 1 1

Scan (0,0): '1' found, count=1
  DFS marks (0,0), (0,1), (1,0), (1,1) as '0'

Grid after:
0 0 0 0 0
0 0 0 0 0
0 0 1 0 0
0 0 0 1 1

Scan continues... (2,2): '1' found, count=2
  DFS marks (2,2) as '0'

Scan continues... (3,3): '1' found, count=3
  DFS marks (3,3), (3,4) as '0'

Final count = 3
```

## Approach 2: BFS (Iterative Flood Fill)

### Why Use BFS?

Avoids recursion stack overflow for large grids. Same logic, iterative with queue.

### Algorithm Steps

```
BFS(startI, startJ):
  queue.push({startI, startJ})
  grid[startI][startJ] = '0'

  While queue not empty:
    (i, j) = queue.pop()
    For each neighbor (ni, nj) in 4 directions:
      If in bounds AND grid[ni][nj] == '1':
        grid[ni][nj] = '0'
        queue.push({ni, nj})
```

## Approach 3: Union-Find

### Why Use Union-Find?

Better for dynamic problems (islands merging/splitting). Same complexity for this static problem.

### Algorithm Steps

```
1. Initialize each '1' cell as its own component
2. For each '1' cell, union with right and down neighbors (avoid double-counting)
3. Count distinct roots
```

## Complexity Analysis

**All approaches:**
- Time: O(m × n) - visit each cell once
- Space: O(m × n) worst case for DFS stack or BFS queue

## Why Modify Grid (Mark as '0')?

Simplest way to track "visited" without extra space. If grid modification is forbidden:

```cpp
vector<vector<bool>> visited(m, vector<bool>(n, false));
// Use visited[i][j] instead of modifying grid
```

This adds O(m × n) space.

## Direction Array Pattern

```cpp
int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};

for (auto& d : dirs) {
    int ni = i + d[0], nj = j + d[1];
    if (ni >= 0 && ni < m && nj >= 0 && nj < n && grid[ni][nj] == '1') {
        // process neighbor
    }
}
```

Cleaner than 4 separate if statements.

## Edge Cases

1. **Empty grid**: Return 0
2. **All water**: Return 0
3. **All land**: Return 1 (single island)
4. **Diagonal adjacency**: Not connected (only 4-directional)

## Variant: Number of Distinct Islands

If asked to count **unique shapes**:
- Record path taken during DFS (directions: U/D/L/R)
- Use path string as signature
- Count unique signatures

```cpp
string signature;
void dfs(int i, int j, char dir) {
    if (invalid) return;
    mark_visited();
    signature += dir;
    dfs(i-1, j, 'U');
    dfs(i+1, j, 'D');
    dfs(i, j-1, 'L');
    dfs(i, j+1, 'R');
    signature += 'B';  // Backtrack marker
}
```
