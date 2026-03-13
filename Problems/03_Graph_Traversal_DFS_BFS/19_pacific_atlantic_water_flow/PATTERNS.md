# Patterns to Recognize - Pacific Atlantic Water Flow

## Pattern Category
**Reverse DFS from Boundaries**

## Recognition Triggers

1. **"Water flows to ocean"** - Think reverse: where can ocean reach?
2. **"Touch both edges"** - Intersection of two reachability sets
3. **"Grid with heights"** - DFS/BFS on grid

## Key Insight: Reverse the Problem

Instead of: "From each cell, can water reach both oceans?"
Think: "From each ocean, which cells can reach it?"

This is much more efficient - only 2 DFS traversals instead of m×n.

## The Template

```cpp
// Pacific: top and left edges
// Atlantic: bottom and right edges

vector<vector<bool>> pacific(m, vector<bool>(n, false));
vector<vector<bool>> atlantic(m, vector<bool>(n, false));

// DFS from Pacific edges
for (int c = 0; c < n; c++) dfs(0, c, pacific, 0);
for (int r = 0; r < m; r++) dfs(r, 0, pacific, 0);

// DFS from Atlantic edges
for (int c = 0; c < n; c++) dfs(m-1, c, atlantic, 0);
for (int r = 0; r < m; r++) dfs(r, n-1, atlantic, 0);

// Find intersection
for (int r = 0; r < m; r++)
    for (int c = 0; c < n; c++)
        if (pacific[r][c] && atlantic[r][c])
            result.push_back({r, c});
```

## DFS Logic (Reversed)

```cpp
void dfs(int r, int c, vector<vector<bool>>& visited, int prevHeight) {
    if (outOfBounds || visited[r][c]) return;
    if (heights[r][c] < prevHeight) return;  // Can't flow uphill

    visited[r][c] = true;
    // Explore 4 directions
    for (auto [dr, dc] : directions) {
        dfs(r + dr, c + dc, visited, heights[r][c]);
    }
}
```

## Time & Space Complexity

- Time: O(m × n) - each cell visited at most twice
- Space: O(m × n) for visited arrays

## Common Mistakes

1. **Forward vs reverse flow**: Reverse means water flows "uphill" from ocean
2. **Boundary conditions**: Include edges in initial DFS
3. **Comparing with prevHeight wrong direction**: heights[r][c] >= prevHeight

## Interview Discussion Points

1. **Why reverse the problem?**
   - Forward: O(m×n) DFS calls, each O(m×n) = O((mn)²)
   - Reverse: 2 DFS calls, each O(m×n) = O(mn)
   - Classic optimization technique

2. **BFS vs DFS?**
   - Both work, same complexity
   - DFS is cleaner with recursion
   - BFS uses queue, more code

3. **Why compare >= instead of > in DFS?**
   - Water flows to equal or lower heights
   - In reverse: we go to equal or higher
   - `heights[r][c] >= prevHeight`

4. **Practical connection:**
   - Think of layers that affect both edges
   - Objects that span across boundaries
   - Multi-source reachability analysis

## C++11 Specific Notes

```cpp
#include <vector>

// 2D boolean visited array
std::vector<std::vector<bool>> pacific(m, std::vector<bool>(n, false));

// Direction array (C++11 style)
std::vector<std::pair<int, int>> dirs = {{0,1}, {1,0}, {0,-1}, {-1,0}};

// Or use initializer list directly
for (auto [dr, dc] : std::vector<std::pair<int,int>>{{0,1},{1,0},{0,-1},{-1,0}}) {
    // C++17: structured bindings work here
    // C++11: use dirs[i].first, dirs[i].second
}

// Result as vector of pairs
std::vector<std::vector<int>> result;
result.push_back({r, c});  // C++11 initializer list
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Visited** | `std::vector<std::vector<bool>>` | 2D grid tracking |
| **Directions** | `std::vector<std::pair<int,int>>` | 4-directional movement |
| **Result** | `std::vector<std::vector<int>>` | List of coordinates |
| **Initialization** | Brace initializer `{r, c}` | Clean coordinate creation |

## Related Problems

- Number of Islands
- Surrounded Regions
- Longest Increasing Path in Matrix
