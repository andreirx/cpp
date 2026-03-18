# Patterns to Recognize - Word Search

## Pattern Category
**Grid DFS with Backtracking**

## Recognition Triggers

1. **"Grid/matrix"** - 2D traversal
2. **"Path exists"** - DFS search
3. **"Sequential/adjacent"** - Order matters
4. **"Same cell not used twice"** - Visited tracking with backtracking

## Core Backtracking Template

```cpp
bool dfs(int row, int col, int idx) {
    // Success: matched entire word
    if (idx == word.length()) return true;

    // Failure: out of bounds, wrong char, or already visited
    if (row < 0 || row >= m || col < 0 || col >= n) return false;
    if (board[row][col] != word[idx]) return false;

    // Mark visited (modify in place)
    char temp = board[row][col];
    board[row][col] = '#';

    // Explore 4 directions
    bool found = dfs(row-1, col, idx+1) ||
                 dfs(row+1, col, idx+1) ||
                 dfs(row, col-1, idx+1) ||
                 dfs(row, col+1, idx+1);

    // BACKTRACK: Restore original character
    board[row][col] = temp;

    return found;
}
```

## Why Backtracking (Not Flood Fill)?

In Number of Islands, we mark cells permanently:
- Once visited, never need to revisit
- Each cell belongs to exactly one island

In Word Search, we must restore cells:
- Path ABCD might fail at D
- But path ABCE using same A, B, C might succeed
- Must unmark cells to allow reuse in different paths

```
Board:    Word: ABCB
A B C E
S F C S

Path 1: A(0,0) -> B(0,1) -> C(0,2) -> B? No B adjacent to C(0,2)
        Must unmark C(0,2), B(0,1) to try other paths

Path 2: A(0,0) -> different direction...
```

## Visited Tracking Options

### Option 1: Modify Grid (O(1) space, destructive)
```cpp
char temp = board[row][col];
board[row][col] = '#';  // Mark
// ... DFS ...
board[row][col] = temp;  // Restore
```

### Option 2: Separate Visited Array (O(mn) space)
```cpp
vector<vector<bool>> visited(m, vector<bool>(n, false));
visited[row][col] = true;
// ... DFS ...
visited[row][col] = false;
```

### Option 3: Bitmask (limited to small grids)
```cpp
int mask = 0;
mask |= (1 << (row * n + col));  // Mark
// ... DFS ...
mask &= ~(1 << (row * n + col));  // Restore
```

## Early Termination

```cpp
// Short-circuit evaluation
bool found = dfs(row-1, col, idx+1) ||  // If true, skip rest
             dfs(row+1, col, idx+1) ||
             dfs(row, col-1, idx+1) ||
             dfs(row, col+1, idx+1);
```

Once one path succeeds, we stop exploring.

## Time Complexity

Worst case: O(m * n * 4^L) where L = word length
- Start from each cell: O(m * n)
- Each cell branches to 4 directions
- Word length L gives depth L

With pruning (wrong char, visited): Much better in practice.

## Common Mistakes

1. **Forgetting to backtrack**: Permanently marking cells
2. **Wrong base case order**: Check bounds before accessing cell
3. **Not checking all starting points**: Word can start anywhere
4. **Modifying visited before recursion returns**: Must mark before DFS, restore after

## Related Problems

- Word Search II (multiple words, use Trie)
- Number of Islands (no backtracking needed)
- Path Sum (tree DFS, no backtracking needed for visited)
