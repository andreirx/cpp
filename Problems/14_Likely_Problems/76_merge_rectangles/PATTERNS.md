# Patterns to Recognize - Merge Rectangles

## Pattern Category
**2D Sweep Line + Interval Merging**

## Recognition Triggers

1. **"Rectangles"** - 2D interval problem
2. **"Total area"** - Union, not sum
3. **"Overlapping regions counted once"** - Need deduplication
4. **"2D scene", "objects", "bounding boxes"** - Graphics context

## The Core Fusion

This problem fuses two interval patterns:

### From Merge Intervals (Problem 53)
- Sort intervals by start
- Iterate and merge overlapping intervals
- Used here: merge y-intervals at each x position

### From Meeting Rooms II (Problem 56)
- Event-based sweep line
- Process starts (+) and ends (-) in sorted order
- Used here: events at x-coordinates (rectangle opens/closes)

## Algorithm Structure

```
1. Extract events from rectangles:
   - At x1: OPEN event (add y-interval)
   - At x2: CLOSE event (remove y-interval)

2. Sort events by x-coordinate

3. Sweep left to right:
   For each x position:
   a. Calculate area contribution: (x - prev_x) * merged_y_height
   b. Process events (add/remove y-intervals)
   c. Recompute merged y-intervals
   d. prev_x = x
```

## Visual Walkthrough

```
Rectangles: [[0,0,2,2], [1,1,3,3]]

Events:
  x=0: OPEN [0,2]
  x=1: OPEN [1,3]
  x=2: CLOSE [0,2]
  x=3: CLOSE [1,3]

Sweep:
  x=0: prev_x=0
       Active y-intervals: [[0,2]]
       Merged height: 2

  x=1: area += (1-0) * 2 = 2
       Active y-intervals: [[0,2], [1,3]]
       Merged: [[0,3]] -> height: 3

  x=2: area += (2-1) * 3 = 3
       Remove [0,2], Active: [[1,3]]
       Merged: [[1,3]] -> height: 2

  x=3: area += (3-2) * 2 = 2
       Remove [1,3], Active: []

Total area: 2 + 3 + 2 = 7
```

## The Y-Interval Merging Step

At each x position, we have a set of active y-intervals. Apply merge intervals:

```cpp
int getMergedHeight(vector<pair<int,int>>& yIntervals) {
    if (yIntervals.empty()) return 0;

    sort(yIntervals.begin(), yIntervals.end());

    int height = 0;
    int start = yIntervals[0].first;
    int end = yIntervals[0].second;

    for (size_t i = 1; i < yIntervals.size(); i++) {
        if (yIntervals[i].first <= end) {
            end = max(end, yIntervals[i].second);  // Merge
        } else {
            height += end - start;  // Add previous merged interval
            start = yIntervals[i].first;
            end = yIntervals[i].second;
        }
    }
    height += end - start;  // Don't forget last interval

    return height;
}
```

## Coordinate Compression Variant

When coordinates are large but rectangle count is small:

```cpp
// Extract unique x and y coordinates
set<int> xs, ys;
for (auto& rect : rectangles) {
    xs.insert(rect[0]); xs.insert(rect[2]);
    ys.insert(rect[1]); ys.insert(rect[3]);
}

// Map to compressed indices
map<int, int> xMap, yMap;
int idx = 0;
for (int x : xs) xMap[x] = idx++;
// ...
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Sweep Line + Sort | O(n^2 log n) | O(n) |
| Segment Tree on Y | O(n log n) | O(n) |
| Coordinate Compression | O(n^2) | O(n^2) |

For n <= 200, O(n^2 log n) is acceptable.

## Common Mistakes

1. **Forgetting to process last segment**: Area after final close event
2. **Wrong event ordering**: Process CLOSE before OPEN at same x? Depends on problem
3. **Integer overflow**: Large coordinates require `long long`
4. **Off-by-one in coordinates**: Rectangle [0,0,2,2] covers 0,1 on each axis

## Interview Discussion Points

1. **Why sweep line?**
   - Reduces 2D to 1D at each x position
   - Processes events in sorted order
   - Natural extension of Meeting Rooms II

2. **Why merge intervals for y?**
   - At each x, we have a 1D interval problem
   - Direct application of Merge Intervals
   - Computes actual covered height

3. **How to handle large coordinates?**
   - Coordinate compression maps to smaller range
   - Or: only process at actual event x-values (no grid)

4. **Segment tree optimization?**
   - For frequent y-interval add/remove
   - Lazy propagation for range updates
   - Beyond typical interview scope

## C++11 Specific Notes

```cpp
// Event structure (C++11 struct with comparison)
struct Event {
    int x;
    int y1, y2;
    int type;  // 1 = OPEN, -1 = CLOSE
};

// Custom sort with lambda
sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
    if (a.x != b.x) return a.x < b.x;
    return a.type > b.type;  // OPEN before CLOSE at same x
});

// multiset for active intervals (allows duplicates)
multiset<pair<int,int>> active;
active.insert({y1, y2});
active.erase(active.find({y1, y2}));  // Remove one instance
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Events** | `vector<Event>` | Store all events |
| **Sorting** | `std::sort` with lambda | Custom event order |
| **Active Y-intervals** | `multiset<pair<int,int>>` | Add/remove with duplicates |
| **Large numbers** | `long long` | Avoid overflow |
| **Modular arithmetic** | Manual mod | Result mod 10^9+7 |

## Related Patterns

- **Skyline Problem**: Same sweep line, different output (contour)
- **Calendar Booking**: Event-based overlap counting
- **Range Coverage**: Similar to y-interval merging
- **2D Range Trees**: Advanced spatial queries
