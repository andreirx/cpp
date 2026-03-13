# Pacific Atlantic Water Flow - Solution

## The Core Insight

Instead of asking "from each cell, can water reach both oceans?" (expensive), ask the **reverse**: "from each ocean, which cells can water flow FROM?"

Water flows from high to low, but if we reverse the flow direction (low to high), we can BFS/DFS from ocean edges inward.

## Approach: Reverse Flow from Oceans

### Why Reverse?

Forward: For each of m×n cells, do expensive path finding to both oceans.
Reverse: Two traversals (one from each ocean), then intersect results.

### Algorithm Steps

```
1. pacific = cells reachable from Pacific (top and left edges)
2. atlantic = cells reachable from Atlantic (bottom and right edges)
3. Return intersection of pacific and atlantic

reachableFrom(startCells):
  visited = set()
  queue = startCells
  While queue not empty:
    (i, j) = queue.pop()
    visited.add((i, j))
    For each neighbor (ni, nj):
      If not visited AND heights[ni][nj] >= heights[i][j]:
        queue.push((ni, nj))
  Return visited
```

### Key: Reverse Flow Condition

```cpp
// Forward: water flows downhill
heights[neighbor] <= heights[current]

// Reverse: trace uphill from ocean
heights[neighbor] >= heights[current]
```

### Walkthrough Example

```
heights:
  [1, 2, 2, 3, 5]
  [3, 2, 3, 4, 4]
  [2, 4, 5, 3, 1]
  [6, 7, 1, 4, 5]
  [5, 1, 1, 2, 4]

Pacific (top/left edges):
  Start: top row + left column
  BFS uphill from edges

Atlantic (bottom/right edges):
  Start: bottom row + right column
  BFS uphill from edges

Cells reachable by BOTH: intersect
```

## DFS Alternative

```cpp
void dfs(int i, int j, vector<vector<bool>>& visited, int prevHeight) {
    if (out_of_bounds || visited[i][j] || heights[i][j] < prevHeight) return;

    visited[i][j] = true;
    for (auto& [di, dj] : dirs) {
        dfs(i + di, j + dj, visited, heights[i][j]);
    }
}

// Initialize from ocean edges
for (int j = 0; j < n; j++) dfs(0, j, pacific, 0);        // Top row
for (int i = 0; i < m; i++) dfs(i, 0, pacific, 0);        // Left column
for (int j = 0; j < n; j++) dfs(m-1, j, atlantic, 0);     // Bottom row
for (int i = 0; i < m; i++) dfs(i, n-1, atlantic, 0);     // Right column
```

## Complexity Analysis

**Time: O(m × n)**
- Each cell visited at most twice (once for each ocean)

**Space: O(m × n)**
- Two visited matrices
- Recursion stack or BFS queue

## Why Two Separate Traversals?

Could we do one traversal tracking "reaches Pacific" and "reaches Atlantic" flags?

Yes, but it's messier. Two separate traversals is cleaner and same complexity.

## Edge Cases

1. **Single cell**: Touches both oceans → return [[0,0]]
2. **Single row**: All cells touch both → return all
3. **Single column**: Same
4. **All same height**: All cells flow everywhere → return all
5. **Peak in middle, valleys at edges**: Only the peak might reach both

## Common Mistake: Wrong Flow Direction

```cpp
// WRONG: This is forward flow from cell
if (heights[ni][nj] <= heights[i][j])

// CORRECT: Reverse flow (from ocean going uphill)
if (heights[ni][nj] >= heights[i][j])
```

## Visualization

```
Pacific ~~~     1  2  2  3 [5]
  ~~~           3  2  3 [4][4]
   |            2  4 [5] 3  1
   v            6  7  1  4  5
                5  1  1  2  4
                          Atlantic
                          ~~~

[5] cells can reach both oceans
They form a "ridge" that drains to both sides
```

## Why This Pattern is Important

"Reverse the problem" appears in:
- Pacific Atlantic (reverse flow direction)
- Surrounded Regions (start from edges, mark safe)
- Multi-source BFS (start from all sources simultaneously)

When checking property from many sources to few targets, start from targets.
