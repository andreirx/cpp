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

### Why Start from the Top-Right Corner?

The top-right corner is one of exactly two positions where a single comparison
eliminates an entire row or an entire column. The other is the bottom-left
corner. The remaining two corners (top-left and bottom-right) do not have this
property.

**Why top-left fails:** At position (0,0), every value to the right is larger
AND every value below is larger. If target > matrix[0][0], it could be in the
same row OR the same column — you cannot eliminate either. Both directions are
"increasing," so the comparison gives no discriminating information.

**Why bottom-right fails:** At position (m-1, n-1), every value to the left is
smaller AND every value above is smaller. If target < matrix[m-1][n-1], it
could be anywhere above or to the left. Same ambiguity.

**Why top-right works:** At position (0, n-1):
- Everything to the LEFT in the same row is smaller (row is sorted)
- Everything BELOW in the same column is larger (column is sorted)

The two directions point in opposite order. This creates a decision point:

```
current = matrix[row][col]

If target < current:
  Target cannot be in this column (everything below is even larger).
  Eliminate the entire column: col--

If target > current:
  Target cannot be in this row (everything to the left is even smaller).
  Eliminate the entire row: row++
```

**The invariant:** After each comparison, the target (if it exists) lies within
the submatrix matrix[row..m-1][0..col]. Each step shrinks this submatrix by one
row or one column.

**Worked example:**

```
Target = 14

[1,  4,  7, 11, [15]]  ← start at (0,4)=15, 14<15, col--
[2,  5,  8, [12], 19]  ← (0,3)=11, 14>11, row++; (1,3)=12, 14>12, row++
[3,  6,  9, [16], 22]  ← (2,3)=16, 14<16, col--
[10, 13,[14], 17, 24]  ← (2,2)=9, 14>9, row++; (3,2)=14, found!

Steps: 15 → 11 → 12 → 16 → 9 → 14  (6 comparisons)
```

**Why O(m + n):** Each comparison eliminates one row or one column. There are m
rows and n columns. After at most m + n comparisons, the search space is empty
or the target is found. No step is wasted — the submatrix strictly shrinks.

**Why binary search cannot achieve O(log(mn)) here:** In Matrix I, the global
sort order means every element has a unique rank in a single sorted sequence.
In Matrix II, the partial ordering means element 8 could be in row 0 column 4
or row 2 column 2 — there is no single sorted sequence to bisect. The staircase
walk is the optimal strategy for this weaker constraint.

**Bottom-left starting point** works symmetrically: at (m-1, 0), values
increase to the right and decrease upward. The logic inverts (go right if
target > current, go up if target < current) but the invariant and complexity
are identical.

```cpp
bool searchMatrixII(vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int row = 0, col = n - 1;  // Top-right

    while (row < m && col >= 0) {
        if (matrix[row][col] == target) return true;
        if (matrix[row][col] > target) col--;
        else row++;
    }
    return false;
}
```

**Time: O(m + n)** — at most m + n steps, each O(1).
