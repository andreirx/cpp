# Recognition Patterns - Search a 2D Matrix II

## When to Apply This Pattern

1. **2D data with partial sorting** - Rows sorted AND columns sorted, but NOT flattened
2. **Search in 2D space** - Looking for existence or position
3. **Cannot use simple binary search** - No single sorted sequence
4. **Need better than O(mn)** - Linear scan too slow

## Pattern Signals

- "Rows sorted left to right"
- "Columns sorted top to bottom"
- Matrix search where flattened approach doesn't work
- Need O(m + n) or O(log(mn)) solution

## Why NOT Binary Search on Flattened Array?

In Problem 43 (Search a 2D Matrix):
```
[1,  3,  5,  7]
[10, 11, 16, 20]
[23, 30, 34, 60]
```
Row 2 starts at 10 > 7 (end of row 1). Can treat as [1,3,5,7,10,11,16,20,23,30,34,60].

In THIS problem:
```
[1,  4,  7, 11, 15]
[2,  5,  8, 12, 19]
[3,  6,  9, 16, 22]
```
Row 2 starts at 2 < 15 (end of row 1). NOT a flattened sorted array.

## The Staircase Insight

**Top-Right Corner (row=0, col=n-1):**
- Element is LARGEST in its row
- Element is SMALLEST in its column
- If target > element: go DOWN (eliminate current row)
- If target < element: go LEFT (eliminate current column)
- One direction increases, one decreases → can always make progress

**Bottom-Left Corner (row=m-1, col=0):**
- Element is SMALLEST in its row
- Element is LARGEST in its column
- If target > element: go RIGHT
- If target < element: go UP

Both corners work. Top-right is more common.

## Interview Tips

1. **Clarify which Matrix II variant** - Make sure it's NOT the flattened version
2. **Draw the matrix** - Visualize staircase movement
3. **Explain why corners are special** - Show interviewer you understand the property
4. **Discuss both corners** - Shows flexibility
5. **Connect to spatial queries** - In practice: "This is how you'd search a spatially-indexed canvas"

## Common Mistakes

1. **Binary search on rows then columns** - O(m log n) works but not optimal
2. **Starting from wrong corner** - Top-left or bottom-right don't work (both directions same trend)
3. **Off-by-one on boundaries** - Check row >= 0 AND col < n

## Complexity Analysis

| Approach | Time | Space |
|----------|------|-------|
| Brute Force | O(mn) | O(1) |
| Binary Search per row | O(m log n) | O(1) |
| **Staircase (optimal)** | **O(m + n)** | **O(1)** |

## Related Patterns

- **Staircase elimination** - Also used in Count Negatives
- **Two-pointer on 2D** - Generalization of 1D two-pointer
- **Spatial partitioning** - Quad-tree also eliminates regions
