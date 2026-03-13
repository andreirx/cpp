# Maximum Sum Subarray of Size K

**Difficulty:** Easy
**Frequency:** High
**Category:** Sliding Window, Array

## Problem Statement

Given an array of integers and a number `k`, find the **maximum sum** of a subarray of size `k`.

## Constraints

- `1 <= nums.length <= 10^5`
- `-10^4 <= nums[i] <= 10^4`
- `1 <= k <= nums.length`

## Examples

### Example 1
```
Input: nums = [2, 1, 5, 1, 3, 2], k = 3
Output: 9
Explanation: Subarray [5, 1, 3] has the maximum sum of 9.
```

### Example 2
```
Input: nums = [2, 3, 4, 1, 5], k = 2
Output: 7
Explanation: Subarray [2, 5] wait no... [4, 1] = 5, [1, 5] = 6, [3, 4] = 7. Yes, [3, 4] = 7.
```

## Key Insight

This is the simplest **fixed-size sliding window** problem. The window size never changes - we just slide it across the array.

Instead of recalculating the sum each time (O(k) per position), we can update it incrementally: add the new element, subtract the old one.
