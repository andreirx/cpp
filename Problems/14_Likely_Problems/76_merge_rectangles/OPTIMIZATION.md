# Segment Tree Optimization for Rectangle Area Union

## What Problem Does This Solve?

The naive algorithm at each x-coordinate:
```
1. Collect all active y-intervals into a vector    O(n)
2. Sort them by y1                                  O(n log n)
3. Merge overlapping intervals                      O(n)
4. Sum lengths of merged intervals                  O(n)
```

This is **O(n log n) per x-event**. With O(n) events → **O(n² log n) total**.

The segment tree reduces "query total covered y-length" from O(n log n) to **O(1)**.

**Result: O(n log n) total.**

---

## The Key Insight

We don't rebuild anything at each x. We maintain **ONE segment tree** that tracks y-coverage, updated incrementally:

```
┌─────────────────────────────────────────────────────────────────┐
│  BEFORE SWEEP                                                   │
│  ─────────────                                                  │
│  1. Extract all unique y-coordinates from all rectangles        │
│  2. Build ONE segment tree over these y-values                  │
│  3. Tree leaves represent segments [yᵢ, yᵢ₊₁)                   │
│                                                                 │
│  DURING SWEEP (at each x-event)                                 │
│  ──────────────────────────────                                 │
│  - OPEN event:  tree.add(y1, y2)      → O(log n) update        │
│  - CLOSE event: tree.remove(y1, y2)   → O(log n) update        │
│  - Query covered length: tree.root    → O(1) read              │
└─────────────────────────────────────────────────────────────────┘
```

---

## Tree Node Structure

Each node tracks TWO values:

```cpp
struct Node {
    int count;         // Rectangles FULLY covering this segment
    long long covered; // Total y-length covered in this subtree
};
```

**count** is the key:
- `count > 0` → entire segment is covered (regardless of children)
- `count == 0` → coverage comes from children (if any)

This **replaces explicit interval merging**.

---

## The Update Formula

After any modification, propagate up:

```cpp
void pushUp(int node, int lo, int hi) {
    if (count[node] > 0) {
        // Fully covered by at least one rectangle
        covered[node] = ys[hi] - ys[lo];
    } else if (lo + 1 == hi) {
        // Leaf with no coverage
        covered[node] = 0;
    } else {
        // Internal: sum of children
        covered[node] = covered[left_child] + covered[right_child];
    }
}
```

---

## Complete Visual Walkthrough

### Input Rectangles

```
Rectangles:
  A: [0, 0, 3, 4]  (x from 0 to 3, y from 0 to 4)
  B: [1, 2, 4, 6]  (x from 1 to 4, y from 2 to 6)

2D View:
     y
     6 ┌─────────┐
       │    B    │
     4 ├────┬────┤
       │  A │ AB │
     2 │    ├────┤
       │    │  B │
     0 └────┴────┴───► x
       0    1    3    4

Events (sorted by x):
  x=0: OPEN  A [y: 0-4]
  x=1: OPEN  B [y: 2-6]
  x=3: CLOSE A [y: 0-4]
  x=4: CLOSE B [y: 2-6]
```

### Step 1: Build Segment Tree on Y-axis

Extract unique y-values: {0, 2, 4, 6}

Tree covers segments: [0,2), [2,4), [4,6)

```
                    [0,6)
                  count=0
                 covered=0
                /         \
           [0,4)           [4,6)
          count=0          count=0
         covered=0        covered=0
         /      \
     [0,2)     [2,4)
    count=0   count=0
   covered=0 covered=0
     L=2       L=2          L=2

L = segment length (ys[hi] - ys[lo])
```

---

### Step 2: Process x=0, OPEN A [y: 0-4]

Add interval [0,4) to tree. Node [0,4) gets count=1.

```
                    [0,6)
                  count=0
                 covered=4    ← 4 + 0
                /         \
           [0,4)           [4,6)
          count=1          count=0
      ──►covered=4◄──     covered=0
         /      \
     [0,2)     [2,4)
    count=0   count=0
   covered=0 covered=0

[0,4) has count=1, so covered = 4-0 = 4
[0,6) has count=0, so covered = child sum = 4+0 = 4
```

**Total covered = 4**

---

### Step 3: Process x=1, OPEN B [y: 2-6]

First, compute area from x=0 to x=1:
```
Area += (1-0) × 4 = 4
```

Now add interval [2,6) to tree:
- [2,4) gets count=1
- [4,6) gets count=1

```
                    [0,6)
                  count=0
                 covered=6    ← 4 + 2
                /         \
           [0,4)           [4,6)
          count=1          count=1
         covered=4     ──►covered=2◄──
         /      \
     [0,2)     [2,4)
    count=0   count=1
   covered=0 covered=2

Note: [2,4) now has count=1, but [0,4) ALSO has count=1
      So [0,4).covered = 4 (because its own count=1)
      The child's count=1 is "nested" - doesn't matter

[4,6) has count=1, so covered = 6-4 = 2
[0,6) has count=0, so covered = 4+2 = 6
```

**Total covered = 6**

---

### Step 4: Process x=3, CLOSE A [y: 0-4]

First, compute area from x=1 to x=3:
```
Area += (3-1) × 6 = 12
Running total: 4 + 12 = 16
```

Now remove interval [0,4) from tree. Node [0,4) gets count=0.

```
                    [0,6)
                  count=0
                 covered=4    ← 2 + 2
                /         \
           [0,4)           [4,6)
          count=0          count=1
      ──►covered=2◄──     covered=2
         /      \
     [0,2)     [2,4)
    count=0   count=1
   covered=0 covered=2

[0,4) now has count=0, so covered = sum of children = 0+2 = 2
[0,6) has count=0, so covered = 2+2 = 4
```

**Total covered = 4**

---

### Step 5: Process x=4, CLOSE B [y: 2-6]

First, compute area from x=3 to x=4:
```
Area += (4-3) × 4 = 4
Running total: 16 + 4 = 20
```

Now remove interval [2,6):
- [2,4) gets count=0
- [4,6) gets count=0

```
                    [0,6)
                  count=0
                 covered=0    ← 0 + 0
                /         \
           [0,4)           [4,6)
          count=0          count=0
         covered=0        covered=0
         /      \
     [0,2)     [2,4)
    count=0   count=0
   covered=0 covered=0

All counts are 0, tree is empty.
```

**Total covered = 0**

---

### Final Result

```
Total Area = 4 + 12 + 4 = 20

Verification:
  Rectangle A: 3 × 4 = 12
  Rectangle B: 3 × 4 = 12
  Overlap region: (3-1) × (4-2) = 2 × 2 = 4
  Union = 12 + 12 - 4 = 20 ✓
```

---

## The Full Picture: Tree Evolution Over X

```
x=0                x=1                x=3                x=4
│                  │                  │                  │
▼                  ▼                  ▼                  ▼

  [0,6)              [0,6)              [0,6)              [0,6)
 cov=0              cov=4              cov=6              cov=4              cov=0
   │                  │                  │                  │                  │
   ▼                  ▼                  ▼                  ▼                  ▼
┌──────┐          ┌──────┐          ┌──────┐          ┌──────┐          ┌──────┐
│[0,4) │          │[0,4) │          │[0,4) │          │[0,4) │          │[0,4) │
│cnt=0 │    +A    │cnt=1 │    +B    │cnt=1 │    -A    │cnt=0 │    -B    │cnt=0 │
│cov=0 │   ───►   │cov=4 │   ───►   │cov=4 │   ───►   │cov=2 │   ───►   │cov=0 │
└──────┘          └──────┘          └──────┘          └──────┘          └──────┘
┌──────┐          ┌──────┐          ┌──────┐          ┌──────┐          ┌──────┐
│[4,6) │          │[4,6) │          │[4,6) │          │[4,6) │          │[4,6) │
│cnt=0 │          │cnt=0 │          │cnt=1 │          │cnt=1 │          │cnt=0 │
│cov=0 │          │cov=0 │          │cov=2 │          │cov=2 │          │cov=0 │
└──────┘          └──────┘          └──────┘          └──────┘          └──────┘

Area:      0      ──4──►      4      ──12─►     16     ──4──►      20
                  (1-0)×4           (3-1)×6           (4-3)×4
```

---

## Mapping Rectangles to Tree Operations

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              2D SPACE                                       │
│                                                                             │
│     y                                                                       │
│     6 ┌─────────┐                                                           │
│       │    B    │         Each VERTICAL EDGE of a rectangle                 │
│     4 ├────┬────┤         becomes an EVENT on the x-axis:                   │
│       │  A │    │                                                           │
│     2 │    ├────┤           Left edge  → OPEN event  (add y-interval)       │
│       │    │    │           Right edge → CLOSE event (remove y-interval)    │
│     0 └────┴────┴──► x                                                      │
│       0    1    3    4                                                      │
│            │    │    │                                                      │
│            ▼    ▼    ▼                                                      │
│       ┌────┬────┬────┬────┐                                                 │
│       │ +A │ +B │ -A │ -B │   ◄── Events sorted by x                        │
│       └────┴────┴────┴────┘                                                 │
│                                                                             │
├─────────────────────────────────────────────────────────────────────────────┤
│                           SEGMENT TREE (on Y-axis)                          │
│                                                                             │
│     The tree doesn't know about x.                                          │
│     It only tracks: "which y-ranges are currently covered?"                 │
│                                                                             │
│     At each x-event:                                                        │
│       1. Query tree.covered[root] → current y-height                        │
│       2. Area += (x - prev_x) × y-height                                    │
│       3. Update tree with +interval or -interval                            │
│       4. prev_x = x                                                         │
│                                                                             │
│     Tree represents a "vertical slice" at current x position.               │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## Complexity Comparison

| Operation | Naive (multiset + merge) | Segment Tree |
|-----------|--------------------------|--------------|
| Add y-interval | O(log n) insert | O(log n) update |
| Remove y-interval | O(log n) erase | O(log n) update |
| Query total covered | **O(n log n)** sort+merge | **O(1)** read root |
| **n events total** | **O(n² log n)** | **O(n log n)** |

The segment tree eliminates the expensive merge step entirely.

---

## C++ Implementation

```cpp
class SegmentTree {
    int n;                      // Number of y-segments
    std::vector<int> count;     // How many rects fully cover each segment
    std::vector<long long> covered; // Total covered length in subtree
    std::vector<int> ys;        // Actual y-coordinates

    void pushUp(int node, int lo, int hi) {
        if (count[node] > 0) {
            // Fully covered by at least one rectangle
            covered[node] = ys[hi] - ys[lo];
        } else if (lo + 1 == hi) {
            // Leaf with no coverage
            covered[node] = 0;
        } else {
            // Internal: sum of children
            covered[node] = covered[2*node+1] + covered[2*node+2];
        }
    }

    void update(int node, int lo, int hi, int qlo, int qhi, int delta) {
        if (qhi <= lo || hi <= qlo) return;  // No overlap

        if (qlo <= lo && hi <= qhi) {
            // Fully covered by query range
            count[node] += delta;
        } else {
            // Partial overlap: recurse
            int mid = (lo + hi) / 2;
            update(2*node+1, lo, mid, qlo, qhi, delta);
            update(2*node+2, mid, hi, qlo, qhi, delta);
        }

        pushUp(node, lo, hi);
    }

public:
    SegmentTree(std::vector<int>& yCoords) : ys(yCoords) {
        n = ys.size() - 1;  // n segments between n+1 points
        count.assign(4 * n, 0);
        covered.assign(4 * n, 0);
    }

    void add(int y1, int y2) {
        // Convert y-values to indices
        int lo = std::lower_bound(ys.begin(), ys.end(), y1) - ys.begin();
        int hi = std::lower_bound(ys.begin(), ys.end(), y2) - ys.begin();
        update(0, 0, n, lo, hi, +1);
    }

    void remove(int y1, int y2) {
        int lo = std::lower_bound(ys.begin(), ys.end(), y1) - ys.begin();
        int hi = std::lower_bound(ys.begin(), ys.end(), y2) - ys.begin();
        update(0, 0, n, lo, hi, -1);
    }

    long long query() {
        return covered[0];  // Root contains total
    }
};
```

---

## Using the Segment Tree in Rectangle Area

```cpp
long long rectangleArea(std::vector<std::vector<int>>& rectangles) {
    // 1. Collect all unique y-coordinates
    std::set<int> ySet;
    for (auto& rect : rectangles) {
        ySet.insert(rect[1]);
        ySet.insert(rect[3]);
    }
    std::vector<int> ys(ySet.begin(), ySet.end());

    // 2. Build segment tree
    SegmentTree tree(ys);

    // 3. Create events
    std::vector<std::tuple<int, int, int, int>> events;  // x, type, y1, y2
    for (auto& rect : rectangles) {
        events.push_back({rect[0], +1, rect[1], rect[3]});  // OPEN
        events.push_back({rect[2], -1, rect[1], rect[3]});  // CLOSE
    }
    std::sort(events.begin(), events.end());

    // 4. Sweep
    long long area = 0;
    int prevX = std::get<0>(events[0]);

    for (auto& [x, type, y1, y2] : events) {
        // Add area contribution
        area += (long long)(x - prevX) * tree.query();

        // Update tree
        if (type == +1) tree.add(y1, y2);
        else tree.remove(y1, y2);

        prevX = x;
    }

    return area % 1000000007;
}
```

---

## Summary

```
┌─────────────────────────────────────────────────────────────┐
│  NAIVE: At each x, sort and merge all y-intervals          │
│         O(n log n) per event → O(n² log n) total            │
│                                                             │
│  SEGMENT TREE: Maintain coverage state incrementally        │
│         O(log n) update, O(1) query → O(n log n) total      │
│                                                             │
│  The tree represents a "snapshot" of y-coverage at any x.   │
│  It evolves as we sweep, but is never rebuilt.              │
└─────────────────────────────────────────────────────────────┘
```
