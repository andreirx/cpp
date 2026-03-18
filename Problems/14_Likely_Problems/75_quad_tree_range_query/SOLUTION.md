# Solution - Quad-Tree Range Query

## Core Insight

Divide 2D space recursively into quadrants. Each internal node has 4 children (NW, NE, SW, SE). Leaves store actual points. For queries, skip entire quadrants that don't intersect the query rectangle.

## Why Recursive Spatial Decomposition Works

### The Pruning Invariant

Every quad-tree node owns a rectangular region. Every point stored in that node's subtree
lies within that region. This is the spatial containment invariant.

Consequence: if a query rectangle does NOT intersect a node's region, then NO point in
that node's entire subtree can be inside the query rectangle. We can skip the entire
subtree — potentially millions of points — with a single rectangle intersection test.

This is the same principle behind binary search (skip half the array because the target
can't be there), extended to 2D. Binary search eliminates half the data per step.
Quad-tree eliminates up to 3/4 per step (3 of 4 quadrants).

### Why O(log n) Average Query Depth

Each subdivision halves both dimensions. After d subdivisions, each leaf region has area
= (total area) / 4^d. For n uniformly distributed points:
- The tree has depth O(log_4 n) = O(log n)
- Each query rectangle intersects O(1) nodes at each depth level (for small queries)
- Total nodes visited: O(log n)

The "+k" in O(log n + k) comes from reporting: once we reach leaves, we must enumerate
the k matching points.

### The Degenerate Case: O(n)

If all points cluster in the same tiny region, the tree becomes a linked list of
subdivisions. Every query touching that region visits all nodes. This is why:
- Production quad-trees enforce a maximum depth
- Some implementations use a minimum region size (stop subdividing below a threshold)
- Alternatives like R-trees handle non-uniform distributions better

### Quad-Tree vs Binary Search vs Grid

| Structure | Dimension | Pruning per step | Best for |
|---|---|---|---|
| Binary search | 1D | Eliminate 1/2 | Sorted arrays |
| BST / balanced tree | 1D | Eliminate 1/2 | Dynamic sorted data |
| Quad-tree | 2D | Eliminate up to 3/4 | 2D point queries |
| Octree | 3D | Eliminate up to 7/8 | 3D spatial queries |
| K-D tree | kD | Eliminate 1/2 per dimension | Higher dimensions |

The pattern: recursive decomposition + containment invariant = logarithmic pruning.

## Data Structures

```cpp
struct Point {
    int x, y, id;
};

struct QuadTreeNode {
    // Bounding rectangle
    int x1, y1, x2, y2;

    // Children (nullptr if leaf)
    QuadTreeNode* children[4];  // NW, NE, SW, SE

    // Points (only in leaves)
    vector<Point> points;

    // Configuration
    static const int MAX_POINTS = 4;
};
```

## Algorithm: Insert

```
insert(node, point):
    if point not in node's bounds:
        return false

    if node is leaf:
        if node.points.size < MAX_POINTS:
            node.points.add(point)
            return true
        else:
            subdivide(node)
            // fall through to internal node case

    // Internal node: find correct child
    child = getQuadrant(node, point.x, point.y)
    return insert(child, point)
```

### Subdivision

When a leaf exceeds capacity:
1. Create 4 children with subdivided bounds
2. Redistribute existing points to appropriate children
3. Node becomes internal (points list cleared)

```
subdivide(node):
    midX = (x1 + x2) / 2
    midY = (y1 + y2) / 2

    node.children[NW] = new Node(x1, midY, midX, y2)
    node.children[NE] = new Node(midX, midY, x2, y2)
    node.children[SW] = new Node(x1, y1, midX, midY)
    node.children[SE] = new Node(midX, y1, x2, midY)

    for point in node.points:
        insert(node, point)  // Will go to correct child
    node.points.clear()
```

## Algorithm: Query

```
query(node, queryRect):
    results = []

    if not intersects(node.bounds, queryRect):
        return results  // Prune entire subtree

    if node is leaf:
        for point in node.points:
            if point inside queryRect:
                results.add(point.id)
    else:
        for child in node.children:
            if child != null:
                results.addAll(query(child, queryRect))

    return results
```

### Intersection Check

Two rectangles intersect if:
```
!(rect1.x2 < rect2.x1 ||  // rect1 left of rect2
  rect1.x1 > rect2.x2 ||  // rect1 right of rect2
  rect1.y2 < rect2.y1 ||  // rect1 below rect2
  rect1.y1 > rect2.y2)    // rect1 above rect2
```

## Walkthrough

Insert points: (10,10), (50,50), (20,20), (80,80), (15,15)
Initial bounds: (0,0) to (100,100)

```
Step 1-4: All go into root (capacity 4)
Root: [(10,10), (50,50), (20,20), (80,80)]

Step 5: Insert (15,15) - exceeds capacity, subdivide
        midX = 50, midY = 50

        NW (0,50)-(50,100): []
        NE (50,50)-(100,100): [(50,50), (80,80)]
        SW (0,0)-(50,50): [(10,10), (20,20), (15,15)]
        SE (50,0)-(100,50): []
```

Query (0,0)-(30,30):
```
Root intersects → recurse
  NW doesn't intersect (y >= 50) → skip
  NE doesn't intersect → skip
  SW intersects → check points
    (10,10) in query → add
    (20,20) in query → add
    (15,15) in query → add
  SE doesn't intersect → skip

Result: [id of (10,10), (20,20), (15,15)]
```

## Complexity Analysis

**Insert: O(log n) average**
- Tree depth is O(log n) for balanced distribution
- Each level: O(1) work

**Query: O(log n + k)**
- Visit O(log n) nodes that intersect query
- Return k points

**Space: O(n)**
- Each point stored once
- Internal nodes add O(n) overhead

**Worst Case: O(n)**
- All points in same small region → tree degenerates to linked list
- Mitigations: minimum region size, maximum depth

## Edge Cases

1. **Point exactly on boundary** - Define clear rule (e.g., >= goes right/up)
2. **Query rect contains entire space** - Returns all points (expected)
3. **Query rect outside space** - Returns empty
4. **Duplicate coordinates** - Reject or allow (design choice)
5. **Integer overflow in midpoint** - Use `mid = left + (right - left) / 2`

## Optimizations

1. **Lazy subdivision** - Don't subdivide until query benefits
2. **Bulk loading** - Insert all points then build tree (better balance)
3. **Caching** - Remember recent queries if viewport moves slowly
4. **Spatial hashing hybrid** - Use grid for dense regions

## Practical Applications

```cpp
class InfiniteCanvas {
    QuadTree objects;

    void render(Viewport vp) {
        // Only process objects in viewport - O(log n + visible)
        auto visible = objects.query(vp.bounds());
        for (auto& obj : visible) {
            obj.draw();
        }
    }

    void selectInRect(Rect selection) {
        // Find selected objects efficiently
        auto selected = objects.query(selection);
        highlightAll(selected);
    }
};
```

Instead of scanning ALL objects (O(n)), spatial indexing gives O(log n + k) where k = visible objects.
