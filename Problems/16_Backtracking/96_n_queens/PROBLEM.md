# N-Queens

**Difficulty:** Hard
**Frequency:** High
**Category:** Backtracking, Constraint Satisfaction
**LeetCode:** 51

## Problem Statement

The **n-queens** puzzle is the problem of placing `n` queens on an `n x n` chessboard such that no two queens attack each other.

Given an integer `n`, return all distinct solutions to the n-queens puzzle. You may return the answer in any order.

Each solution contains a distinct board configuration of the n-queens' placement, where `'Q'` and `'.'` both indicate a queen and an empty space, respectively.

## Constraints

- `1 <= n <= 9`

## Examples

### Example 1
```
Input: n = 4
Output: [[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]
Explanation: There exist two distinct solutions to the 4-queens puzzle.
```

### Example 2
```
Input: n = 1
Output: [["Q"]]
```

## Key Insight

This is **constraint satisfaction backtracking**:
- Place one queen per row (reduces search space)
- For each row, try each column
- Check constraints: no queen in same column, same diagonal

**Constraint checking:**
- Column: track which columns are used
- Main diagonal (top-left to bottom-right): row - col is constant
- Anti-diagonal (top-right to bottom-left): row + col is constant

## Interview Context

Classic CS problem demonstrating:
- Backtracking with constraint propagation
- Efficient constraint checking (O(1) per check)
- State representation choices (board vs. column array)
- Solution reconstruction from state
