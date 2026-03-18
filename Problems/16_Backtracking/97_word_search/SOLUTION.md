# Word Search - Solution

## The Core Insight

Two critical realizations:
1. **Must try all starting positions**: Word can begin at any matching cell
2. **Must backtrack**: Failed paths don't block successful alternatives

## Algorithm Steps

```
For each cell (i, j) where board[i][j] == word[0]:
  If DFS(i, j, 0) returns true:
    Return true
Return false

DFS(row, col, idx):
  If idx == word.length: Return true (matched entire word)

  If out of bounds OR board[row][col] != word[idx]:
    Return false

  // Mark as visited (in-place)
  temp = board[row][col]
  board[row][col] = '#'

  // Explore 4 directions
  found = DFS(row-1, col, idx+1) OR
          DFS(row+1, col, idx+1) OR
          DFS(row, col-1, idx+1) OR
          DFS(row, col+1, idx+1)

  // BACKTRACK: Restore cell
  board[row][col] = temp

  Return found
```

## Walkthrough Example

```
Board:             Word: "SEE"
A B C E
S F C S
A D E E

Step 1: Find cells matching 'S'
  - (1,0) = 'S'
  - (1,3) = 'S'

Step 2: Try DFS from (1,0)
  DFS(1,0,0): board[1][0]='S' matches word[0]='S'
    Mark (1,0) as '#'
    DFS(0,0,1): board[0][0]='A' != word[1]='E', return false
    DFS(2,0,1): board[2][0]='A' != 'E', return false
    DFS(1,-1,1): out of bounds, return false
    DFS(1,1,1): board[1][1]='F' != 'E', return false
    All failed, restore (1,0)='S'
    Return false

Step 3: Try DFS from (1,3)
  DFS(1,3,0): board[1][3]='S' matches word[0]='S'
    Mark (1,3) as '#'
    DFS(0,3,1): board[0][3]='E' matches word[1]='E'
      Mark (0,3) as '#'
      DFS(-1,3,2): out of bounds, return false
      DFS(1,3,2): board[1][3]='#' (visited), return false
      DFS(0,2,2): board[0][2]='C' != 'E', return false
      DFS(0,4,2): out of bounds, return false
      All failed, restore (0,3)='E'
      Return false
    DFS(2,3,1): board[2][3]='E' matches word[1]='E'
      Mark (2,3) as '#'
      DFS(1,3,2): visited '#', return false
      DFS(3,3,2): out of bounds, return false
      DFS(2,2,2): board[2][2]='E' matches word[2]='E'
        idx+1 = 3 = word.length, RETURN TRUE!

Result: true
```

## Why In-Place Marking Works

```cpp
char temp = board[row][col];  // Save original
board[row][col] = '#';        // Mark visited

// ... DFS explores neighbors ...

board[row][col] = temp;       // Restore original
```

This works because:
1. '#' is not a valid letter, so matching fails
2. Original value is restored after exploring all paths from this cell
3. Future paths from different starting points will see the original grid

## Grid Backtracking vs Standard Backtracking

Standard backtracking (Permutations, Subsets, Combination Sum) operates on an **implicit**
decision tree — the tree structure is defined by the choices at each step, and no physical
graph exists in memory.

Grid backtracking is different in three ways:

| Aspect | Standard Backtracking | Grid Backtracking |
|---|---|---|
| Structure | Implicit (no graph in memory) | Explicit (grid exists) |
| Branching | Variable (depends on choices) | Fixed (4 directions always) |
| Visited tracking | `used[]` array or `start` index | In-place cell mutation |
| State restoration | `pop_back()` or `used[i]=false` | Restore original character |
| Multiple starts | Single root | Every matching cell is a root |

**Why in-place marking instead of a visited array?**

A separate `visited[m][n]` array works but wastes O(mn) space. Since the grid already exists
and each cell holds a character, we can temporarily overwrite it with a sentinel value ('#').
This doubles as both "mark visited" and "prevent re-matching" — '#' won't match any letter
in the target word.

**Why we MUST backtrack (unlike flood fill):**

In Number of Islands or BFS shortest path, cells are marked permanently because each cell
belongs to exactly one connected component or has exactly one shortest distance. In word
search, the same cell might appear on multiple valid paths:

```
Board:   A B A
         A B A

Word: "ABA"

Path 1: (0,0)→(0,1)→(0,2) works
Path 2: (0,0)→(1,0)→... might also work

If we permanently mark (0,0) after Path 1, Path 2 starting from (1,0)
can never use (0,0) again — even though it's a DIFFERENT path.
```

The grid is a shared resource. Backtracking (unmark after exploration) ensures each path
gets a clean view of the grid.

## Complexity Analysis

**Time:** O(m * n * 4^L)
- Starting points: O(m * n)
- Each DFS explores 4 directions for L levels: 4^L paths

**Space:** O(L)
- Recursion depth = word length
- In-place marking uses no extra space

## Optimization: Prune Early

```cpp
// Count character frequencies
unordered_map<char, int> boardCount, wordCount;
for (char c : word) wordCount[c]++;
for (auto& row : board)
    for (char c : row) boardCount[c]++;

// If any char in word appears more than in board, impossible
for (auto& [c, cnt] : wordCount) {
    if (boardCount[c] < cnt) return false;
}
```

This O(m*n + L) check can eliminate impossible cases immediately.

## Optimization: Reverse Word

If word ends with rarer character than it starts with, search reversed word:

```cpp
int firstCount = 0, lastCount = 0;
for (auto& row : board) {
    for (char c : row) {
        if (c == word[0]) firstCount++;
        if (c == word.back()) lastCount++;
    }
}
if (firstCount > lastCount) {
    reverse(word.begin(), word.end());
}
```

Fewer starting points = fewer DFS calls.

## Edge Cases

1. **Single character word**: Return true if char exists in grid
2. **Word longer than grid cells**: Impossible, return false
3. **All same characters**: Must track visited carefully
4. **Word == reverse(word)**: Same result either direction

## Word Search II Extension

For multiple words:
1. Build Trie from all words
2. Single DFS pass, matching against Trie
3. O(m * n * 4^L) for all words combined vs O(k * m * n * 4^L) for k words separately
