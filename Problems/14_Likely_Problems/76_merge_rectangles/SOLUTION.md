# Merge Rectangles - Solution

## The Core Insight

Extend 1D interval algorithms to 2D:
- **X-axis**: Sweep line (Meeting Rooms II pattern)
- **Y-axis**: Merge intervals at each x position

## What is a Sweep Line?

A sweep line is a general algorithmic paradigm for solving geometric problems. The idea:

**Reduce a 2D problem to a sequence of 1D problems** by sweeping a vertical line from
left to right across the plane. At each "event" (a point where something changes), solve
a 1D problem on the current vertical slice.

The paradigm has three components:

1. **Events**: Things that happen at specific x-coordinates. For rectangles:
   - A rectangle's left edge = OPEN event (add its y-interval to the active set)
   - A rectangle's right edge = CLOSE event (remove its y-interval)

2. **Active set**: The set of objects currently intersected by the sweep line. For this
   problem, it's the set of y-intervals from all rectangles whose left edge we've passed
   but whose right edge we haven't.

3. **Event processing**: At each x-coordinate where an event occurs, update the active
   set and compute whatever metric you need from the current 1D slice.

The power of sweep line: instead of reasoning about 2D regions directly (hard), you
reason about 1D intervals at each vertical slice (the well-understood Merge Intervals
problem).

### Sweep Line in Other Problems

| Problem | Events | Active set | 1D query |
|---|---|---|---|
| This (rectangle area) | Left/right edges | Y-intervals | Merged height |
| Meeting Rooms II | Meeting start/end | Active meetings | Count |
| Skyline Problem | Building left/right | Active heights | Max height |
| Segment intersection | Segment endpoints | Active segments | Pairwise intersection |

The framework is identical. Only the 1D query changes.

## Why This Works

A 2D area can be decomposed into vertical strips. Each strip has:
- Fixed x-range: `[prev_x, curr_x]`
- Variable y-coverage: union of active y-intervals

Area of strip = width * merged_y_height

## Algorithm Steps

```
1. Create events:
   - Each rectangle [x1,y1,x2,y2] generates:
     - OPEN event at x1: add interval [y1,y2]
     - CLOSE event at x2: remove interval [y1,y2]

2. Sort events by x-coordinate

3. Initialize:
   - active = multiset of y-intervals
   - prev_x = first event's x
   - total_area = 0

4. Process each x position:
   a. Get merged y-height from active intervals
   b. area += (curr_x - prev_x) * merged_height
   c. Process all events at curr_x (add/remove intervals)
   d. prev_x = curr_x

5. Return total_area
```

## Detailed Walkthrough

```
Input: [[0,0,2,2], [1,0,3,1]]

Generate events:
  (0, OPEN, [0,2])
  (2, CLOSE, [0,2])
  (1, OPEN, [0,1])
  (3, CLOSE, [0,1])

Sort by x:
  (0, OPEN, [0,2])
  (1, OPEN, [0,1])
  (2, CLOSE, [0,2])
  (3, CLOSE, [0,1])

Sweep:
  x=0: prev_x = 0
       Process: add [0,2]
       Active: {[0,2]}

  x=1: height = merge([0,2]) = 2
       area += (1-0) * 2 = 2
       Process: add [0,1]
       Active: {[0,2], [0,1]}
       prev_x = 1

  x=2: height = merge([0,2], [0,1]) = 2  (merged to [0,2])
       area += (2-1) * 2 = 2
       Process: remove [0,2]
       Active: {[0,1]}
       prev_x = 2

  x=3: height = merge([0,1]) = 1
       area += (3-2) * 1 = 1
       Process: remove [0,1]
       Active: {}
       prev_x = 3

Total: 2 + 2 + 1 = 5
```

## The Merge Y-Intervals Function

Direct application of Merge Intervals algorithm:

```cpp
long long getMergedHeight(const multiset<pair<int,int>>& active) {
    if (active.empty()) return 0;

    // Copy to vector and sort (already sorted in multiset)
    vector<pair<int,int>> intervals(active.begin(), active.end());

    long long height = 0;
    int start = intervals[0].first;
    int end = intervals[0].second;

    for (size_t i = 1; i < intervals.size(); i++) {
        if (intervals[i].first <= end) {
            // Overlapping, extend
            end = max(end, intervals[i].second);
        } else {
            // Gap, add previous interval and start new
            height += end - start;
            start = intervals[i].first;
            end = intervals[i].second;
        }
    }

    // Don't forget last interval
    height += end - start;

    return height;
}
```

## Complexity Analysis

**Time: O(n^2 log n)**
- n events, each triggers merge of up to n intervals
- Merge is O(n log n) due to sorting
- Total: O(n) events * O(n log n) merge = O(n^2 log n)

**Space: O(n)**
- Event list: O(n)
- Active set: O(n)
- Merge buffer: O(n)

## Segment Tree Optimization

The naive approach is O(n² log n). A segment tree reduces this to **O(n log n)**.

| Approach | Time | When to Use |
|----------|------|-------------|
| Naive merge | O(n² log n) | n <= 200, interview |
| Segment tree | O(n log n) | n > 200, production |

**What it optimizes:** The "query total covered y-length" step - from O(n log n) to O(1).

**Key insight:** One segment tree for the entire sweep (not one per x-coordinate). The tree tracks y-coverage state and is updated incrementally at each x-event.

**See [OPTIMIZATION.md](OPTIMIZATION.md) for:**
- Detailed explanation of what exactly gets optimized
- ASCII diagrams showing tree evolution at each x-event
- Full C++ implementation
- Visual walkthrough with rectangles mapped to tree operations

## C++ Implementation Notes

```cpp
// Event structure
struct Event {
    int x;
    int y1, y2;
    int type;  // 1 = OPEN (add), -1 = CLOSE (remove)
};

// Sort: by x, then OPEN before CLOSE at same x
// (OPEN before CLOSE ensures we don't undercount at segment start)
bool cmp(const Event& a, const Event& b) {
    if (a.x != b.x) return a.x < b.x;
    return a.type > b.type;
}

// Active intervals: multiset allows duplicate intervals
multiset<pair<int,int>> active;

// Add interval
active.insert({y1, y2});

// Remove one instance of interval
active.erase(active.find({y1, y2}));
```

## Edge Cases

1. **Single rectangle**: Return its area
2. **No overlap**: Sum of all areas
3. **Full containment**: Larger rectangle dominates
4. **Same rectangle multiple times**: Duplicate y-intervals (handled by multiset)
5. **Zero-width or zero-height**: Shouldn't happen per constraints

## Why Multiset?

Two rectangles can have identical y-intervals:
- `[[0,0,2,2], [1,0,3,2]]` both have y-interval `[0,2]`
- When sweeping, need to track both separately
- `multiset` allows duplicates, `set` doesn't

## Alternative: Coordinate Compression Grid

For small n, simpler approach:

```cpp
// Extract all unique x and y values
vector<int> xs, ys;
for (rect : rectangles) {
    xs.push_back(rect[0]); xs.push_back(rect[2]);
    ys.push_back(rect[1]); ys.push_back(rect[3]);
}
sort and unique xs, ys;

// Create grid of cells
// For each cell, check if any rectangle covers it
// Sum areas of covered cells

// Time: O(n^3) - n^2 cells, n rectangles to check
// Simpler but slower
```

## Interview Tips

1. **Start with 1D analogy**: "This is like Merge Intervals, but in 2D"
2. **Draw the decomposition**: Show vertical strips
3. **Mention Meeting Rooms II**: Show you recognize the sweep line pattern
4. **Discuss complexity**: O(n^2 log n) is fine for n <= 200
5. **Know segment tree exists**: Even if you don't implement it
