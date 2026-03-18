# Combination Sum II

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, Array, Sorting
**LeetCode:** 40

## Problem Statement

Given a collection of candidate numbers (`candidates`) and a target number (`target`), find all unique combinations in `candidates` where the candidate numbers sum to `target`.

Each number in `candidates` may only be used **once** in the combination.

**Note:** The solution set must not contain duplicate combinations.

## Constraints

- `1 <= candidates.length <= 100`
- `1 <= candidates[i] <= 50`
- `1 <= target <= 30`

## Examples

### Example 1
```
Input: candidates = [10,1,2,7,6,1,5], target = 8
Output: [[1,1,6],[1,2,5],[1,7],[2,6]]
```

### Example 2
```
Input: candidates = [2,5,2,1,2], target = 5
Output: [[1,2,2],[5]]
```

## Key Insight

This is **bounded selection backtracking** with duplicate handling:
1. Sort array to group duplicates together
2. Skip duplicate elements at the same recursion level (not same branch)
3. Each element used at most once per combination

**Critical difference from Combination Sum I:**
- Combination Sum I: Unlimited reuse of elements
- Combination Sum II: Each element used at most once, duplicates in input require careful handling

## Interview Context

Tests understanding of:
- Backtracking with constraints
- Duplicate elimination via sorting + skip logic
- The difference between "skip at same level" vs "skip in same branch"
