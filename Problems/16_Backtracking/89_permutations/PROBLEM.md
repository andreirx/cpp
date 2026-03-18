# Permutations

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking
**LeetCode:** 46

## Problem Statement

Given an array `nums` of distinct integers, return **all possible permutations**. You can return the answer in any order.

A permutation is an arrangement of all elements where order matters. For n distinct elements, there are n! permutations.

## Constraints

- `1 <= nums.length <= 6`
- `-10 <= nums[i] <= 10`
- All integers in `nums` are **unique**

## Examples

### Example 1
```
Input: nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

### Example 2
```
Input: nums = [0,1]
Output: [[0,1],[1,0]]
```

### Example 3
```
Input: nums = [1]
Output: [[1]]
```

## Key Interview Insight

This problem establishes the **core backtracking template** that applies to nearly all backtracking problems:

```
backtrack(state):
    if is_complete(state):
        record(state)
        return
    for each choice in available_choices(state):
        make_choice(state, choice)
        backtrack(state)
        undo_choice(state, choice)  // BACKTRACK
```

Understanding this template is essential for solving combinations, subsets, N-Queens, Sudoku, and dozens of other problems.
