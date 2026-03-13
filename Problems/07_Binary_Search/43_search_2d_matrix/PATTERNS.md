# Patterns to Recognize - Search a 2D Matrix

## Pattern Category
**Staircase Search / Binary Search on 2D**

## Recognition Triggers

1. **"Sorted rows and columns"** - Searchable structure
2. **"Find element in matrix"** - 2D search
3. **"O(m + n) or O(log(mn))"** - Better than O(mn)

## Two Approaches

### 1. Staircase Search O(m + n)

Start from top-right (or bottom-left):
- If target < current: go left (eliminate column)
- If target > current: go down (eliminate row)

```cpp
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int row = 0, col = n - 1;

    while (row < m && col >= 0) {
        if (matrix[row][col] == target) return true;
        else if (target < matrix[row][col]) col--;
        else row++;
    }

    return false;
}
```

### 2. Binary Search O(log(mn))

Treat matrix as flattened sorted array (if rows are fully sorted):

```cpp
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int left = 0, right = m * n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int val = matrix[mid / n][mid % n];
        if (val == target) return true;
        else if (val < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}
```

## Which to Use?

| Matrix Type | Best Approach |
|-------------|---------------|
| Rows & cols sorted (LeetCode 240) | Staircase O(m+n) |
| Fully sorted (LeetCode 74) | Binary Search O(log mn) |

## Visual Example (Staircase)

```
[1,  4,  7, 11]
[2,  5,  8, 12]
[3,  6,  9, 16]
[10, 13, 14, 17]

Target = 5, Start at 11

11 > 5 → go left to 7
7 > 5 → go left to 4
4 < 5 → go down to 5
Found!
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Staircase | O(m + n) | O(1) |
| Binary Search | O(log(mn)) | O(1) |

## Common Mistakes

1. **Wrong starting corner**: Top-right or bottom-left only
2. **Boundary conditions**: Check row/col bounds in loop
3. **Wrong problem variant**: Different approaches for different sortings

## Related Problems

- Search a 2D Matrix II
- Kth Smallest Element in Sorted Matrix
- Count Negative Numbers in Sorted Matrix
