# Patterns to Recognize - Number of Islands

## Pattern Category
**Grid as Graph + Connected Components**

## Recognition Triggers

1. **"2D grid"** - Implicit graph (cells are nodes, adjacency is edges)
2. **"Connected"** - Graph traversal (DFS/BFS)
3. **"Count groups"** - Connected components

## Grid as Graph Mental Model

```
Each cell (i, j) is a node
Edges connect to 4 neighbors: (i-1,j), (i+1,j), (i,j-1), (i,j+1)

Land cells ('1') are valid nodes
Water cells ('0') are not part of graph
```

## Approach Template

```cpp
int numIslands = 0;
for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
        if (grid[i][j] == '1') {
            numIslands++;
            dfs(grid, i, j);  // Mark entire island as visited
        }
    }
}
```

## DFS vs BFS

| Aspect | DFS | BFS |
|--------|-----|-----|
| Implementation | Recursive or stack | Queue |
| Space | O(m*n) worst case stack | O(min(m,n)) for BFS frontier |
| Style | Cleaner code | Better for large grids |

## Marking Visited

Three options:
1. **Modify grid**: Change '1' to '0' or '#' (destructive)
2. **Separate visited array**: O(m*n) extra space
3. **Union-Find**: Different approach entirely

Modifying grid is cleanest for interviews if allowed.

## Direction Array Pattern

```cpp
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

for (int d = 0; d < 4; d++) {
    int nx = x + dx[d];
    int ny = y + dy[d];
    if (inBounds(nx, ny) && grid[nx][ny] == '1') {
        dfs(grid, nx, ny);
    }
}
```

## Time & Space

| Method | Time | Space |
|--------|------|-------|
| DFS (recursive) | O(m*n) | O(m*n) call stack |
| DFS (iterative) | O(m*n) | O(m*n) stack |
| BFS | O(m*n) | O(min(m,n)) queue |
| Union-Find | O(m*n * α) | O(m*n) |

## Common Mistakes

1. **Not checking bounds**: Always verify (nx, ny) is valid
2. **8-directional instead of 4**: Problem specifies horizontal/vertical only
3. **Not marking before recursive call**: Can cause infinite loops
4. **Char vs int**: grid[i][j] is '1' (char), not 1 (int)

## Related Problems

- Max Area of Island (return largest component size)
- Surrounded Regions
- Pacific Atlantic Water Flow
- Clone Graph
