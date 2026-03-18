# Longest Increasing Path in Matrix - Solution

## The Core Insight

The matrix forms an **implicit DAG** where edges go from smaller to larger values. The "strictly increasing" constraint guarantees no cycles, so we can use DFS + memoization efficiently.

## Problem Restatement

Find the longest path in a DAG where nodes are cells and edges connect adjacent cells with strictly increasing values.

## Approach: DFS + Memoization

### Why It Works

Each cell can only reach cells with strictly larger values. This means:
1. We can never revisit a cell on a path (no cycles)
2. The longest path from any cell is fixed - compute once, reuse

### Algorithm Steps

```
1. Create memo[m][n] initialized to 0
2. For each cell (i,j):
   a. If memo[i][j] != 0: return cached value
   b. Otherwise: DFS to all valid larger neighbors
   c. memo[i][j] = 1 + max(paths from neighbors)
3. Return max(memo[i][j]) for all cells
```

### Walkthrough Example

```
Matrix: [[9,9,4],
         [6,6,8],
         [2,1,1]]

DFS from (2,1) value=1:
  Neighbors: (2,0)=2 is larger
  DFS from (2,0) value=2:
    Neighbors: (1,0)=6 is larger
    DFS from (1,0) value=6:
      Neighbors: (0,0)=9 is larger
      DFS from (0,0) value=9: no larger neighbors, return 1
      memo[0][0] = 1
    memo[1][0] = 1 + 1 = 2
  memo[2][0] = 1 + 2 = 3
memo[2][1] = 1 + 3 = 4

Path: 1 -> 2 -> 6 -> 9, length 4
```

### Why No Visited Array Needed

In typical DFS, we need a visited array to avoid infinite loops. Here:
- We only move to LARGER values
- We can never return to a smaller value
- Therefore, no cycles are possible
- Memoization serves as our "visited" - memo[i][j] != 0 means computed

## Complexity Analysis

**Time: O(m * n)**
- Each cell computed exactly once
- Each cell has at most 4 neighbors
- Total work: O(4 * m * n) = O(m * n)

**Space: O(m * n)**
- Memo array: O(m * n)
- Recursion stack: O(m * n) worst case (long diagonal path)

## Direction Array Technique

```cpp
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

for (int d = 0; d < 4; d++) {
    int ni = i + dx[d];
    int nj = j + dy[d];
    // Process (ni, nj)
}
```

This is cleaner than 4 separate if statements.

## Edge Cases

1. **Single cell**: Return 1
2. **All same values**: No increasing path, return 1 for each cell
3. **Strictly decreasing**: Must find the longest chain
4. **Large grid**: Memoization prevents TLE

## Alternative: Topological Sort (BFS)

```
1. Compute "in-degree" for each cell (count smaller neighbors)
2. Queue all cells with in-degree 0 (local minima)
3. BFS: remove cell, decrement neighbors' in-degrees
4. Track "level" - max level reached is answer
```

This processes cells in topological order, computing path length level by level.

## Which Approach to Use?

| Factor | DFS + Memo | Topological BFS |
|--------|------------|-----------------|
| Intuition | More natural | Less obvious |
| Implementation | Simpler | More code |
| Stack depth | Can be deep | No recursion |
| Parallelism | Hard | Possible |

DFS + Memoization is preferred for interviews due to simplicity.

## Follow-up: Return the Actual Path

```cpp
// Store path endpoints in memo, reconstruct backwards
pair<int,int> memo[m][n];  // (length, next cell)

// After finding max, follow the chain
```

## Follow-up: Count All Longest Paths

```cpp
// Store (length, count) pairs
// When merging: if longer, take new count; if equal, add counts
```
