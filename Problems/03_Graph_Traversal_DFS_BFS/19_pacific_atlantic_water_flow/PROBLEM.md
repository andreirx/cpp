# Pacific Atlantic Water Flow

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, DFS, BFS

## Problem Statement

Given an `m x n` matrix of non-negative integers representing heights, water can flow from a cell to neighboring cells with height less than or equal to current cell. Find all cells that can reach both Pacific Ocean (top/left edges) and Atlantic Ocean (bottom/right edges).

## Key Insight

**Reverse thinking**: Instead of asking "can this cell reach oceans?", ask "which cells can the ocean reach?"

DFS/BFS from ocean edges going **uphill** (to cells with height >= current).
Intersection of cells reachable from both oceans is the answer.

```cpp
vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
    int m = heights.size(), n = heights[0].size();
    vector<vector<bool>> pacific(m, vector<bool>(n, false));
    vector<vector<bool>> atlantic(m, vector<bool>(n, false));

    // DFS from Pacific edges (top row, left column)
    for (int j = 0; j < n; j++) dfs(heights, 0, j, pacific, heights[0][j]);
    for (int i = 0; i < m; i++) dfs(heights, i, 0, pacific, heights[i][0]);

    // DFS from Atlantic edges (bottom row, right column)
    for (int j = 0; j < n; j++) dfs(heights, m-1, j, atlantic, heights[m-1][j]);
    for (int i = 0; i < m; i++) dfs(heights, i, n-1, atlantic, heights[i][n-1]);

    // Find intersection
    vector<vector<int>> result;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (pacific[i][j] && atlantic[i][j])
                result.push_back({i, j});
    return result;
}
```
