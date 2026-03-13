# Search a 2D Matrix

**Difficulty:** Medium
**Frequency:** High
**Category:** Binary Search

## Problem Statement
Search for a target in an m x n matrix where each row is sorted and first element of each row is greater than last element of previous row.

## Key Insight
Treat the matrix as a flattened sorted array. Binary search with index conversion.

```cpp
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int left = 0, right = m * n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int val = matrix[mid / n][mid % n];  // Convert to 2D indices

        if (val == target) return true;
        if (val < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}
```

Common question: "find position of key in 2D matrix, rows and columns sorted"
