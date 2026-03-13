# Quad-Tree Range Query

## Problem Statement

Design a data structure to efficiently store and query 2D points. Implement the following operations:

1. `insert(x, y, id)` - Insert a point at coordinates (x, y) with identifier id
2. `query(x1, y1, x2, y2)` - Return all point IDs within the rectangle defined by bottom-left (x1, y1) and top-right (x2, y2)
3. `remove(x, y)` - Remove the point at coordinates (x, y)

The coordinate space is large (potentially infinite canvas), so simple O(n) scans are too slow.

## Examples

**Example 1:**
```
insert(10, 20, 1)
insert(50, 60, 2)
insert(30, 40, 3)
query(0, 0, 40, 50)      → [1, 3]  (points within rectangle)
query(45, 55, 100, 100)  → [2]
remove(10, 20)
query(0, 0, 100, 100)    → [2, 3]
```

**Example 2:**
```
insert(0, 0, "origin")
insert(100, 100, "corner")
insert(50, 50, "center")
query(25, 25, 75, 75)    → ["center"]
```

## Constraints

- Coordinates can be any 32-bit integers
- Up to 10^5 insertions
- Up to 10^5 queries
- Multiple points at same coordinates not allowed

## Key Insights

1. **Spatial partitioning** - Divide space recursively into quadrants
2. **Prune entire regions** - Skip quadrants that don't intersect query rectangle
3. **Logarithmic depth** - Balanced tree gives O(log n) operations

## Why This Matters

This is relevant to **infinite canvas** applications. Key challenges:
- Millions of objects on the canvas
- Need to render only visible viewport
- Selection tools (lasso, rectangle select) must find objects in region
- Object collision/overlap detection

Linear scan O(n) for each viewport update or selection is unacceptable. Spatial data structures like Quad-Trees enable O(log n + k) queries where k = results found.

## Real-World Applications

1. **Rendering engines** - Determine which objects are visible in viewport
2. **Game engines** - Collision detection, spatial queries
3. **GIS/Maps** - Find points of interest in map region
4. **Image processing** - Quadtree image compression
5. **Graphics software** - layer management, canvas systems

## Related Problems

- Search a 2D Matrix II - 2D search with elimination
- Range Module - 1D interval management
- Number of Islands - Grid-based spatial reasoning
