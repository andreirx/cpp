# Find the Duplicate Number

**Difficulty:** Medium
**LeetCode:** 287
**Category:** Binary Search, Two Pointers, Cycle Detection

## Problem Statement

Given an array of integers `nums` containing `n + 1` integers where each integer is in the range `[1, n]` inclusive, there is only one repeated number. Return this repeated number.

You must solve the problem **without** modifying the array and using only O(1) extra space.

## Constraints

- `1 <= n <= 10^5`
- `nums.length == n + 1`
- `1 <= nums[i] <= n`
- All integers appear once except one which appears two or more times.

## Examples

### Example 1
```
Input: nums = [1,3,4,2,2]
Output: 2
```

### Example 2
```
Input: nums = [3,1,3,4,2]
Output: 3
```

### Example 3
```
Input: nums = [1,1]
Output: 1
```

## Follow-up

- How can we prove that at least one duplicate number must exist?
- Can you solve it in O(n) time complexity?

## Key Interview Insight

This problem has a brilliant O(n) time, O(1) space solution using Floyd's cycle detection algorithm. The key insight is to treat the array as a linked list where `nums[i]` points to `nums[nums[i]]`. The duplicate number creates a cycle.
