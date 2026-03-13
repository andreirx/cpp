# Find Minimum in Rotated Sorted Array

**Difficulty:** Medium
**Category:** Binary Search

## Problem Statement
Find the minimum element in a rotated sorted array (no duplicates).

## Key Insight
The minimum is where the "drop" occurs. Binary search to find it.

```cpp
int findMin(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[right]) {
            // Min is in right half
            left = mid + 1;
        } else {
            // Min is in left half (including mid)
            right = mid;
        }
    }
    return nums[left];
}
```
