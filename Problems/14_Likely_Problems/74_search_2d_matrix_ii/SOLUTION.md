# Solution - Search a 2D Matrix II

## Core Insight

Start from a **corner where one direction increases and one decreases**. This lets us eliminate an entire row or column with each comparison.

Top-right corner (0, n-1):
- Going DOWN: values INCREASE
- Going LEFT: values DECREASE

If target > current: go down (target can't be in current row - all left values are smaller)
If target < current: go left (target can't be in current column - all below are larger)

## Approach: Staircase Search

### Algorithm

1. Start at top-right corner: row = 0, col = n - 1
2. While within bounds:
   - If matrix[row][col] == target: FOUND
   - If matrix[row][col] > target: go LEFT (col--)
   - If matrix[row][col] < target: go DOWN (row++)
3. If loop exits: NOT FOUND

### Walkthrough

Matrix:
```
[1,  4,  7, 11, 15]
[2,  5,  8, 12, 19]
[3,  6,  9, 16, 22]
[10, 13, 14, 17, 24]
[18, 21, 23, 26, 30]
```
Target = 14

```
Start: (0, 4) = 15 > 14 → go LEFT
       (0, 3) = 11 < 14 → go DOWN
       (1, 3) = 12 < 14 → go DOWN
       (2, 3) = 16 > 14 → go LEFT
       (2, 2) = 9 < 14  → go DOWN
       (3, 2) = 14 == 14 → FOUND!
```

Path on matrix:
```
[1,  4,  7, 11, 15*]
[2,  5,  8, 12*, 19]
[3,  6,  9*, 16*, 22]
[10, 13, 14*,17, 24]
[18, 21, 23, 26, 30]
```

## Why It Works

**Invariant:** If target exists, it's in the submatrix [row...m-1][0...col].

At each step:
- If current > target: target can't be in column col (all below are ≥ current > target)
  → Eliminate column, go left
- If current < target: target can't be in row (all left are ≤ current < target)
  → Eliminate row, go down

We eliminate exactly one row or one column per step → at most m + n steps.

## Why Top-Left Doesn't Work

At (0, 0):
- Going RIGHT: values INCREASE
- Going DOWN: values INCREASE

If target > current, we don't know whether to go right or down. Both directions have larger values. No elimination possible.

## Alternative: Binary Search per Row

```cpp
for each row:
    binary_search(row, target)
```

Time: O(m log n) - still valid, but staircase is better.

## Complexity

**Time: O(m + n)**
- Each step moves row++ or col--
- row can increase at most m times
- col can decrease at most n times
- Total: at most m + n steps

**Space: O(1)**
- Only two variables: row, col

## Edge Cases

1. **Empty matrix** - Return false immediately
2. **Single element** - Direct comparison
3. **Target smaller than all** - Go left until col < 0
4. **Target larger than all** - Go down until row >= m
5. **Target in corner** - Found on first comparison

## C++ Implementation Notes

```cpp
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    if (matrix.empty() || matrix[0].empty()) return false;

    int m = matrix.size();
    int n = matrix[0].size();

    int row = 0, col = n - 1;  // Start top-right

    while (row < m && col >= 0) {
        if (matrix[row][col] == target) return true;
        else if (matrix[row][col] > target) col--;
        else row++;
    }

    return false;
}
```

## Follow-up: Count Occurrences

If matrix can have duplicates and we need to count occurrences of target:
- Find one occurrence using staircase
- Expand in all directions to count (since duplicates could be anywhere in that "zone")
- Or: binary search to find leftmost in each row where target appears

## Connection to Spatial Queries

This algorithm demonstrates **region elimination** - a core concept in:
- Quad-trees: eliminate quadrants that can't contain target
- R-trees: skip bounding boxes that don't intersect query
- Canvas rendering: skip tiles that are off-screen
