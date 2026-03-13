# Merge Rectangles (Rectangle Area Union)

**Difficulty:** Hard
**Category:** Sweep Line, Interval Merging, Coordinate Compression

## Problem Statement

Given a list of axis-aligned rectangles in a 2D scene, calculate the total area covered by the rectangles. Overlapping regions should be counted only once.

Each rectangle is represented as `[x1, y1, x2, y2]` where:
- `(x1, y1)` is the bottom-left corner
- `(x2, y2)` is the top-right corner

Return the total area modulo `10^9 + 7`.

## Constraints

- `1 <= rectangles.length <= 200`
- `0 <= x1 < x2 <= 10^9`
- `0 <= y1 < y2 <= 10^9`

## Examples

### Example 1: Two Overlapping Rectangles
```
Input: [[0,0,2,2], [1,0,2,3], [1,0,3,1]]
Output: 6

Visual:
  3 |   +--+
    |   |  |
  2 +---+--+
    | A |AB|
  1 +---+--+---+
    | A |AB| C |
  0 +---+--+---+---
    0   1  2   3

A = [0,0,2,2] area = 4
B = [1,0,2,3] area = 3
C = [1,0,3,1] area = 2

Total without overlap: 9
Overlap: 3
Actual covered area: 6
```

### Example 2: Non-Overlapping Rectangles
```
Input: [[0,0,1,1], [2,2,3,3]]
Output: 2

Two separate unit squares.
```

### Example 3: Fully Contained Rectangle
```
Input: [[0,0,4,4], [1,1,3,3]]
Output: 16

Inner rectangle fully contained, doesn't add area.
```

## Key Insight

This is a 2D extension of the interval problems:
1. **Sweep line** (from Meeting Rooms II): Process events at each unique x-coordinate
2. **Interval merging** (from Merge Intervals): At each x position, merge y-intervals

The area is computed as: sum of (delta_x * merged_y_height) across all x segments.

## Why This Problem?

Creative software deals with 2D graphics extensively:
- **Photoshop**: Layer bounding boxes, selection regions
- **Illustrator**: Object bounds for clipping, grouping
- **InDesign**: Text frame overlaps, image placements
- **Premiere**: Video overlay regions, compositing bounds

Understanding 2D rectangle operations is fundamental to graphics programming.

## Problem Variants

### Variant A: Area Union (This Problem)
Compute total area covered by rectangles. Overlapping regions counted once.
- **Technique**: Sweep line + interval merging
- **Complexity**: O(n log n) with segment tree

### Variant B: Bounding Box (Container)
Find the smallest rectangle that contains ALL input rectangles.
- **Technique**: Single pass min/max
- **Complexity**: O(n)

```cpp
// Bounding box is trivial
int minX = INT_MAX, minY = INT_MAX;
int maxX = INT_MIN, maxY = INT_MIN;

for (auto& rect : rectangles) {
    minX = min(minX, rect[0]);
    minY = min(minY, rect[1]);
    maxX = max(maxX, rect[2]);
    maxY = max(maxY, rect[3]);
}

// Bounding box: [minX, minY, maxX, maxY]
// Area: (maxX - minX) * (maxY - minY)
```

### Variant C: Intersection
Find the largest rectangle contained in ALL input rectangles (common overlap).
- **Technique**: Single pass max/min
- **Complexity**: O(n)

```cpp
// Intersection: opposite of bounding box
int maxX1 = INT_MIN, maxY1 = INT_MIN;  // bottom-left of intersection
int minX2 = INT_MAX, minY2 = INT_MAX;  // top-right of intersection

for (auto& rect : rectangles) {
    maxX1 = max(maxX1, rect[0]);
    maxY1 = max(maxY1, rect[1]);
    minX2 = min(minX2, rect[2]);
    minY2 = min(minY2, rect[3]);
}

// Intersection exists if maxX1 < minX2 && maxY1 < minY2
if (maxX1 < minX2 && maxY1 < minY2) {
    // Intersection: [maxX1, maxY1, minX2, minY2]
    // Area: (minX2 - maxX1) * (minY2 - maxY1)
} else {
    // No common overlap - rectangles don't all intersect
}
```

### Comparison

```
Input: [[0,0,3,3], [1,1,4,4], [2,0,5,2]]

Bounding Box (contains all):
  [min(0,1,2), min(0,1,0), max(3,4,5), max(3,4,2)]
  = [0, 0, 5, 4]
  Area = 20

       4 +---+---+
         |   |   |
       3 +---B---+
         |   |   |
       2 +---+---+---+
         | A |A/B| C |
       1 +---+---+---+
         | A |A/B|A/C|
       0 +---+---+---+---
         0   1   2   3   4   5

Union (covered area):
  Sweep line calculation
  Area = 14 (approximate, depends on exact overlaps)

Intersection (common to all):
  [max(0,1,2), max(0,1,0), min(3,4,5), min(3,4,2)]
  = [2, 1, 3, 2]
  Area = 1 (the tiny cell where all three overlap)
```

## Related Problems

- LeetCode 850: Rectangle Area II
- LeetCode 56: Merge Intervals (1D version)
- LeetCode 253: Meeting Rooms II (sweep line concept)
- LeetCode 218: The Skyline Problem (similar sweep line)
