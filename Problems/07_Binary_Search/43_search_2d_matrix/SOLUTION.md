# Search a 2D Matrix - Solution

## The Core Insight

The matrix is essentially a **sorted 1D array** arranged in rows. Treat it as 1D and apply binary search, converting 1D index to 2D coordinates.

## Matrix Property

```
Each row is sorted left to right.
First element of each row > last element of previous row.

[1,  3,  5,  7]
[10, 11, 16, 20]
[23, 30, 34, 60]

Flattened: [1, 3, 5, 7, 10, 11, 16, 20, 23, 30, 34, 60]
```

## Approach: Binary Search with Index Conversion

### Index Conversion

For m×n matrix:
- 1D index `idx` → Row = `idx / n`, Col = `idx % n`
- 2D (row, col) → 1D index = `row * n + col`

### Algorithm Steps

```
1. left = 0, right = m * n - 1
2. While left <= right:
   a. mid = (left + right) / 2
   b. row = mid / n, col = mid % n
   c. If matrix[row][col] == target: return true
   d. If matrix[row][col] < target: left = mid + 1
   e. Else: right = mid - 1
3. Return false
```

### Walkthrough Example

```
matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]]
target = 3
m=3, n=4

left=0, right=11, mid=5
  row=5/4=1, col=5%4=1 → matrix[1][1]=11
  11 > 3 → right = 4

left=0, right=4, mid=2
  row=2/4=0, col=2%4=2 → matrix[0][2]=5
  5 > 3 → right = 1

left=0, right=1, mid=0
  row=0/4=0, col=0%4=0 → matrix[0][0]=1
  1 < 3 → left = 1

left=1, right=1, mid=1
  row=1/4=0, col=1%4=1 → matrix[0][1]=3
  3 == 3 → return true
```

## Complexity Analysis

**Time: O(log(m×n)) = O(log m + log n)**

**Space: O(1)**

## Alternative: Two Binary Searches

1. Binary search to find the row
2. Binary search within that row

```cpp
// Find row where target could be
int top = 0, bot = m - 1;
while (top <= bot) {
    int row = (top + bot) / 2;
    if (target < matrix[row][0]) {
        bot = row - 1;
    } else if (target > matrix[row][n-1]) {
        top = row + 1;
    } else {
        // Target is in this row
        // Binary search in matrix[row]
    }
}
```

Same complexity, arguably clearer.

## C++ Implementation

```cpp
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int left = 0, right = m * n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int val = matrix[mid / n][mid % n];

        if (val == target) return true;
        if (val < target) left = mid + 1;
        else right = mid - 1;
    }

    return false;
}
```

## Edge Cases

1. **Empty matrix**: Return false
2. **Single element**: Check if equals target
3. **Target smaller than all**: Return false
4. **Target larger than all**: Return false

## Variant: Search a 2D Matrix II

Different property: rows sorted, columns sorted, but row-end may not be < next row-start.

```
[1,  4,  7, 11, 15]
[2,  5,  8, 12, 19]
[3,  6,  9, 16, 22]
[10,13, 14, 17, 24]
```

Solution: Start from top-right or bottom-left corner.

```cpp
bool searchMatrixII(vector<vector<int>>& matrix, int target) {
    int row = 0, col = n - 1;  // Top-right

    while (row < m && col >= 0) {
        if (matrix[row][col] == target) return true;
        if (matrix[row][col] > target) col--;
        else row++;
    }
    return false;
}
```

O(m + n) time - can't use pure binary search here.
