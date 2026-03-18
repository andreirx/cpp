# Word Search

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, DFS, Matrix
**LeetCode:** 79

## Problem Statement

Given an `m x n` grid of characters `board` and a string `word`, return `true` if `word` exists in the grid.

The word can be constructed from letters of sequentially adjacent cells, where adjacent cells are horizontally or vertically neighboring. The same letter cell may not be used more than once.

## Constraints

- `m == board.length`
- `n == board[i].length`
- `1 <= m, n <= 6`
- `1 <= word.length <= 15`
- `board` and `word` consists of only lowercase and uppercase English letters

## Examples

### Example 1
```
Input: board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
Output: true
```

### Example 2
```
Input: board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "SEE"
Output: true
```

### Example 3
```
Input: board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCB"
Output: false
```

## Key Insight

This is **grid DFS with visited tracking and backtracking**:

1. Try starting from each cell that matches word[0]
2. DFS in 4 directions, matching word characters in sequence
3. Mark cells as visited during exploration
4. **Unmark** cells when backtracking (critical difference from island problems)

Why backtracking matters:
- Same cell may be part of different paths
- Path A->B->C might fail, but A->D->C might succeed
- After exploring A->B->C, we must unmark B and C to try A->D->C

## Interview Context

Tests understanding of:
- Grid DFS with state management
- Backtracking vs. flood fill (must restore state)
- Early termination optimization
- In-place vs. external visited tracking
