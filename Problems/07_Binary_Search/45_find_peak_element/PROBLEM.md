# Find Peak Element

**Difficulty:** Medium
**Category:** Binary Search

## Problem Statement
Find any peak element (greater than neighbors). nums[-1] = nums[n] = -∞.

## Key Insight
Binary search: if nums[mid] < nums[mid+1], peak is on right; else on left.

```cpp
int findPeakElement(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] < nums[mid + 1]) {
            left = mid + 1;  // Peak is on right
        } else {
            right = mid;     // Peak is on left (including mid)
        }
    }
    return left;
}
```

Works because we're guaranteed to find a peak by following the "uphill" direction.
