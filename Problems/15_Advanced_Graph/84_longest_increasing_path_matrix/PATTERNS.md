# Patterns to Recognize - Longest Increasing Path in Matrix

## Pattern Category
**Grid DFS + Memoization** / DAG Longest Path

## Recognition Triggers

1. **"Longest path"** on grid - Think DFS with memoization
2. **"Strictly increasing/decreasing"** - Guarantees no cycles (DAG)
3. **"Four directions"** - Grid traversal with 4-connectivity
4. **"Matrix path"** - Each cell is a node, adjacent cells are neighbors

## Why This is a DAG Problem

The matrix defines an **implicit DAG** (Directed Acyclic Graph):
- Each cell is a node
- Edge from A to B if adjacent AND matrix[A] < matrix[B]
- **Strictly increasing guarantees no cycles**: a cycle A < B < ... < A implies A < A,
  which is a contradiction. This is why "strictly" is critical — "non-decreasing" would
  allow cycles through equal-valued cells.

```
Example: [[1,2],[3,4]]

DAG edges:  1 -> 2, 1 -> 3, 2 -> 4, 3 -> 4

Longest path: 1 -> 2 -> 4 or 1 -> 3 -> 4 (length 3)
```

**Why this matters**: Longest path in a general graph is NP-hard. In a DAG, it's O(V+E)
because there are no cycles to cause exponential re-exploration. DFS + memoization
computes it by processing nodes in implicit topological order — each cell's answer depends
only on cells with strictly larger values, which are "ahead" in the topological order.

## Core Algorithm

### DFS + Memoization

```cpp
int dfs(int i, int j, matrix, memo) {
    if (memo[i][j] != 0) return memo[i][j];  // Already computed

    int maxLen = 1;  // At minimum, the cell itself

    for (each direction) {
        int ni = i + di, nj = j + dj;
        if (valid(ni, nj) && matrix[ni][nj] > matrix[i][j]) {
            maxLen = max(maxLen, 1 + dfs(ni, nj));
        }
    }

    memo[i][j] = maxLen;
    return maxLen;
}

// Main: try starting from every cell
int result = 0;
for (all cells) {
    result = max(result, dfs(i, j));
}
```

## Why Memoization is Critical

Without memoization: O((m*n)^2) or worse - exponential paths
With memoization: O(m*n) - each cell computed exactly once

```
Example why it helps:
[[1,2,3],
 [6,5,4],
 [7,8,9]]

Starting from 1:
  Path through 2 explores 3->4->5->8->9 and 3->4->5->6->7
Starting from 2:
  Would re-explore same paths! Memoization saves the results.
```

## Alternative: Topological Sort

```cpp
1. Compute in-degree for each cell (count of smaller neighbors)
2. Queue cells with in-degree 0 (local minima)
3. BFS level by level, tracking depth
4. Last level reached = longest path length
```

This processes cells in "sorted order by value" implicitly.

## Time & Space

| Approach | Time | Space |
|----------|------|-------|
| DFS + Memo | O(m*n) | O(m*n) |
| Topological Sort | O(m*n) | O(m*n) |

Both are equivalent, but DFS + memoization is more intuitive.

## Common Mistakes

1. **Not using memoization**: Leads to TLE on large inputs
2. **Returning 0 for base case**: Base case is 1 (cell itself is a path)
3. **Including equal values**: Must be STRICTLY increasing
4. **Boundary checks**: Ensure (ni, nj) is within grid

## Related Problems

- Longest Increasing Subsequence (1D version)
- Pacific Atlantic Water Flow (similar grid traversal)
- Number of Increasing Paths in Grid (count instead of max)
- Matrix Block Sum (different but similar traversal)

## Interview Context

This tests:
- Understanding of DAG properties
- Grid traversal mechanics
- Memoization/DP optimization
- Time complexity analysis

Common follow-ups:
- Return the actual path, not just length
- Count all longest paths
- Handle ties (non-strictly increasing)
