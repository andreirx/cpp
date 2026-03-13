# Recognition Patterns - Quad-Tree Range Query

## When to Apply This Pattern

1. **2D point storage with spatial queries** - Find all points in a rectangle
2. **Infinite or large coordinate space** - Can't use simple 2D array
3. **Frequent queries** - Need sublinear query time
4. **Dynamic updates** - Points are inserted/removed
5. **Rendering/viewport problems** - Which objects are visible?

## Pattern Signals

- "Infinite canvas"
- "Find all objects in region"
- "2D coordinate space"
- "Objects have position"
- "Viewport culling"
- "Spatial indexing"

## Quad-Tree Structure

```
          Root (entire space)
         /    |    |    \
       NW    NE   SW    SE
    / | | \
    (recursive subdivision)
```

Each node represents a rectangular region. When a node has too many points, it splits into 4 children (quadrants):
- **NW**: x < midX, y >= midY
- **NE**: x >= midX, y >= midY
- **SW**: x < midX, y < midY
- **SE**: x >= midX, y < midY

## Operations

### Insert
1. Start at root
2. Find quadrant containing point
3. If leaf with capacity: add point
4. If leaf full: subdivide, redistribute points
5. Recurse into appropriate child

### Query (Rectangle)
1. Start at root
2. If region doesn't intersect query rectangle: return empty
3. If leaf: check each point against query rectangle
4. If internal: recursively query intersecting children
5. Combine results

### Remove
1. Find point
2. Remove from leaf
3. Optionally: merge underfilled nodes

## Complexity

| Operation | Average | Worst Case |
|-----------|---------|------------|
| Insert | O(log n) | O(n)* |
| Query | O(log n + k) | O(n)* |
| Remove | O(log n) | O(n)* |

*Worst case when all points cluster in same region (degenerate tree).

k = number of points in query result.

## Alternatives

| Structure | Insert | Query | Use Case |
|-----------|--------|-------|----------|
| Quad-Tree | O(log n) | O(log n + k) | General 2D |
| R-Tree | O(log n) | O(log n + k) | Rectangles |
| K-D Tree | O(log n) | O(√n + k) | Higher dimensions |
| Grid Hash | O(1) | O(1) per cell | Uniform distribution |

## Interview Tips

1. **Start with the WHY** - "An infinite canvas can't use O(n) scans"
2. **Draw the quadrant split** - Visual helps
3. **Discuss capacity threshold** - Usually 4-16 points per leaf
4. **Mention alternatives** - Shows breadth of knowledge
5. **Connect to job** - "Infinite canvas apps would use this for viewport culling"

## Common Mistakes

1. **Forgetting boundary conditions** - Point on midline: pick consistently (e.g., >= goes to NE/SE)
2. **Not handling empty regions** - Check for null children
3. **Infinite recursion** - Same point can't go in multiple quadrants
4. **Memory leaks** - Clean up during removal

## When NOT to Use Quad-Tree

1. **1D data** - Use segment tree or interval tree
2. **Static data** - K-D tree might be better
3. **Uniform distribution** - Grid hashing is simpler/faster
4. **Very few objects** - O(n) scan is fine
