# Search a 2D Matrix II

## Problem Statement

Write an efficient algorithm that searches for a value `target` in an `m x n` integer matrix. This matrix has the following properties:

- Integers in each **row** are sorted in ascending from left to right
- Integers in each **column** are sorted in ascending from top to bottom

**Note:** This is DIFFERENT from "Search a 2D Matrix" (Problem 43). In that problem, the first integer of each row is greater than the last integer of the previous row, allowing us to treat the matrix as a flattened sorted array. Here, we only have row-wise and column-wise sorting, NOT the flattened property.

## Examples

**Example 1:**
```
Input: matrix = [
  [1,  4,  7, 11, 15],
  [2,  5,  8, 12, 19],
  [3,  6,  9, 16, 22],
  [10, 13, 14, 17, 24],
  [18, 21, 23, 26, 30]
], target = 5
Output: true
```

**Example 2:**
```
Input: matrix = [
  [1,  4,  7, 11, 15],
  [2,  5,  8, 12, 19],
  [3,  6,  9, 16, 22],
  [10, 13, 14, 17, 24],
  [18, 21, 23, 26, 30]
], target = 20
Output: false
```

## Constraints

- `m == matrix.length`
- `n == matrix[i].length`
- `1 <= n, m <= 300`
- `-10^9 <= matrix[i][j] <= 10^9`
- All integers in each row are sorted in ascending order
- All integers in each column are sorted in ascending order
- `-10^9 <= target <= 10^9`

## Key Insights

1. **Cannot use flattened binary search** - Unlike Problem 43, the matrix is NOT a flattened sorted array
2. **Staircase search from corners** - The top-right or bottom-left corners have a unique property: one direction increases, one decreases
3. **Each step eliminates a row OR column** - This gives O(m + n) complexity

## Why This Matters

In an infinite canvas application:
- Objects might be indexed by 2D coordinates (x, y)
- Need to quickly determine if an object exists at a given coordinate
- Spatial queries on sorted 2D data are fundamental to canvas rendering

## Related Problems

- Search a 2D Matrix (Problem 43) - Flattened binary search
- Kth Smallest Element in Sorted Matrix - Binary search on value range
- Count Negative Numbers in Sorted Matrix - Similar staircase approach
