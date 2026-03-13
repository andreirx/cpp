# Patterns - Max Area of Island

## Pattern: Grid DFS with Counting

Same as Number of Islands but return count from DFS instead of just marking.

```cpp
int dfs(grid, i, j) {
    if (out of bounds || water) return 0;
    grid[i][j] = 0;  // mark visited
    return 1 + dfs(up) + dfs(down) + dfs(left) + dfs(right);
}
```

## Key Difference from Number of Islands

- Number of Islands: count how many times we start DFS
- Max Area: track maximum value returned from DFS
