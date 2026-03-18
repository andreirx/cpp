# Permutations II

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, Duplicate Handling
**LeetCode:** 47

## Problem Statement

Given a collection of numbers, `nums`, that might contain **duplicates**, return all possible **unique permutations** in any order.

The key difference from Permutations I: input may have duplicates, but output must not contain duplicate permutations.

## Constraints

- `1 <= nums.length <= 8`
- `-10 <= nums[i] <= 10`

## Examples

### Example 1
```
Input: nums = [1,1,2]
Output: [[1,1,2], [1,2,1], [2,1,1]]
```

### Example 2
```
Input: nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

### Example 3
```
Input: nums = [1,1,1]
Output: [[1,1,1]]
```

## Key Interview Insight

This problem teaches the **duplicate handling pattern** that appears in many backtracking problems:

1. **Sort the input** - brings duplicates together
2. **Skip duplicates at same level** - if `nums[i] == nums[i-1]` and `nums[i-1]` was NOT used, skip

The condition `!used[i-1]` is counterintuitive but essential. It means: "Don't pick the second duplicate unless the first duplicate is already in the permutation."

This ensures among identical elements, they're always used in their original (sorted) order.
