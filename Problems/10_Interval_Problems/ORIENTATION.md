# Interval Problems

## Relevance

Interval problems involve **ranges with start and end points**. They test your ability to handle overlapping regions, scheduling conflicts, and range-based operations efficiently.

**In practice**: Timeline editing (Premiere), scheduling renders, managing time-based assets, booking systems, and any resource allocation with time constraints.

---

## C++ STL Tools

```cpp
#include <vector>
#include <algorithm>
#include <queue>           // For meeting rooms (min-heap)

// Interval representation
struct Interval {
    int start, end;
};
// Or use: std::vector<std::vector<int>> (intervals[i] = {start, end})
// Or use: std::vector<std::pair<int, int>>

// Sorting intervals
std::sort(intervals.begin(), intervals.end());  // By start time

// Custom sort
std::sort(intervals.begin(), intervals.end(),
    [](const auto& a, const auto& b) {
        return a[0] < b[0];  // Sort by start
    });

// Min-heap for end times
std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
```

---

## Detection Patterns

### Interval Problem Signals
| Signal | Example |
|--------|---------|
| "Merge overlapping" | Merge Intervals |
| "Insert interval" | Insert Interval |
| "Minimum rooms/resources" | Meeting Rooms II |
| "Non-overlapping" | Remove minimum intervals |
| "Schedule" or "booking" | Scheduling problems |
| "Conflict detection" | Calendar conflicts |
| Pairs of (start, end) | Any interval problem |

### Keywords
- "interval", "range"
- "overlap", "intersect"
- "merge", "combine"
- "meeting", "schedule"
- "start time", "end time"
- "conflict", "collision"

---

## How to Think About These Problems

### The Interval Mental Model

```
Intervals on a number line:

0    5    10   15   20   25   30
|----+----+----+----+----+----+
  [====]              Interval A: [2, 6]
       [========]     Interval B: [6, 14]
            [====]    Interval C: [10, 15]
                [==]  Interval D: [15, 18]

Overlapping: Two intervals share at least one point
Non-overlapping: No shared points
Adjacent: End of one = start of another
```

### Key Insight: Sort First
```
Almost all interval problems start with SORTING.

Sort by start time: For merging, inserting
Sort by end time: For activity selection, minimizing removals

After sorting, you can process intervals left-to-right
```

### Overlap Detection
```cpp
// Two intervals [a, b] and [c, d] overlap if:
bool overlaps = !(b < c || d < a);
// Equivalent: b >= c && d >= a
// Equivalent: max(a, c) <= min(b, d)

// For [a, b] and [c, d] where a <= c (sorted by start):
bool overlaps = b >= c;  // Simplified
```

### Event-Based Thinking
```
Instead of intervals, think of EVENTS:

Interval [2, 6] becomes:
  - Event at 2: +1 (start)
  - Event at 6: -1 (end)

Sort all events, process in order
Running sum = number of concurrent intervals
```

---

## Solution Templates

### Merge Intervals
```cpp
std::vector<std::vector<int>> merge(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return {};

    // Sort by start time
    std::sort(intervals.begin(), intervals.end());

    std::vector<std::vector<int>> result;
    result.push_back(intervals[0]);

    for (int i = 1; i < intervals.size(); i++) {
        // Check if current overlaps with last merged
        if (intervals[i][0] <= result.back()[1]) {
            // Merge: extend end time
            result.back()[1] = std::max(result.back()[1], intervals[i][1]);
        } else {
            // No overlap: add new interval
            result.push_back(intervals[i]);
        }
    }

    return result;
}
```

### Insert Interval
```cpp
std::vector<std::vector<int>> insert(
    std::vector<std::vector<int>>& intervals,
    std::vector<int>& newInterval) {

    std::vector<std::vector<int>> result;
    int i = 0, n = intervals.size();

    // Add all intervals that come before newInterval
    while (i < n && intervals[i][1] < newInterval[0]) {
        result.push_back(intervals[i]);
        i++;
    }

    // Merge overlapping intervals with newInterval
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = std::min(newInterval[0], intervals[i][0]);
        newInterval[1] = std::max(newInterval[1], intervals[i][1]);
        i++;
    }
    result.push_back(newInterval);

    // Add remaining intervals
    while (i < n) {
        result.push_back(intervals[i]);
        i++;
    }

    return result;
}
```

### Non-Overlapping Intervals (Remove Minimum)
```cpp
int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by END time (greedy: keep intervals that end earliest)
    std::sort(intervals.begin(), intervals.end(),
        [](const auto& a, const auto& b) {
            return a[1] < b[1];
        });

    int count = 0;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] < lastEnd) {
            // Overlap: remove current (it ends later)
            count++;
        } else {
            // No overlap: keep current
            lastEnd = intervals[i][1];
        }
    }

    return count;
}
```

### Meeting Rooms II (Minimum Rooms)
```cpp
int minMeetingRooms(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by start time
    std::sort(intervals.begin(), intervals.end());

    // Min-heap of end times (represents rooms in use)
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    for (const auto& interval : intervals) {
        // If earliest ending meeting is done, reuse that room
        if (!minHeap.empty() && minHeap.top() <= interval[0]) {
            minHeap.pop();
        }
        // Add current meeting's end time
        minHeap.push(interval[1]);
    }

    return minHeap.size();
}

// Alternative: Line sweep
int minMeetingRooms_sweep(std::vector<std::vector<int>>& intervals) {
    std::vector<std::pair<int, int>> events;  // {time, type}

    for (const auto& interval : intervals) {
        events.push_back({interval[0], 1});   // Start: +1
        events.push_back({interval[1], -1});  // End: -1
    }

    // Sort by time, with ends before starts at same time
    std::sort(events.begin(), events.end(),
        [](const auto& a, const auto& b) {
            if (a.first != b.first) return a.first < b.first;
            return a.second < b.second;  // -1 before +1
        });

    int maxRooms = 0, currentRooms = 0;
    for (const auto& [time, type] : events) {
        currentRooms += type;
        maxRooms = std::max(maxRooms, currentRooms);
    }

    return maxRooms;
}
```

### Interval Intersection
```cpp
std::vector<std::vector<int>> intervalIntersection(
    std::vector<std::vector<int>>& A,
    std::vector<std::vector<int>>& B) {

    std::vector<std::vector<int>> result;
    int i = 0, j = 0;

    while (i < A.size() && j < B.size()) {
        // Find intersection
        int start = std::max(A[i][0], B[j][0]);
        int end = std::min(A[i][1], B[j][1]);

        if (start <= end) {
            result.push_back({start, end});
        }

        // Move pointer with smaller end
        if (A[i][1] < B[j][1]) {
            i++;
        } else {
            j++;
        }
    }

    return result;
}
```

---

## Common Patterns

### Sorting Strategies
```
By START time: Merge, insert, most general
By END time: Activity selection, remove minimum
By both: Some complex problems need multiple passes
```

### Line Sweep (Event-Based)
```cpp
// Convert intervals to events
std::vector<std::pair<int, int>> events;
for (auto& interval : intervals) {
    events.push_back({interval.start, +1});  // Open
    events.push_back({interval.end, -1});    // Close
}
std::sort(events.begin(), events.end());

// Process events
int active = 0;
for (auto& [pos, delta] : events) {
    active += delta;
    // active = number of overlapping intervals at this point
}
```

### Greedy Selection
```
For maximum non-overlapping: Sort by end, always take earliest ending
For minimum removal: Same as above, count what you remove
```

---

## Common Mistakes

1. **Wrong overlap condition**
   ```cpp
   // Wrong: strict inequality
   if (a.end < b.start)  // Misses adjacent intervals

   // Right for non-overlapping check:
   if (a.end <= b.start)  // [1,2] and [2,3] don't overlap
   ```

2. **Forgetting to sort**
   ```cpp
   // Most interval algorithms REQUIRE sorted input
   std::sort(intervals.begin(), intervals.end());
   ```

3. **Modifying input during iteration**
   ```cpp
   // Build result separately instead of modifying input
   std::vector<Interval> result;
   ```

4. **Off-by-one in overlap merge**
   ```cpp
   // Check: result.back().end >= current.start
   // Update: result.back().end = max(result.back().end, current.end)
   ```

---

## Complexity Analysis

| Problem | Time | Space |
|---------|------|-------|
| Merge intervals | O(n log n) | O(n) |
| Insert interval | O(n) | O(n) |
| Non-overlapping | O(n log n) | O(1) |
| Meeting rooms II | O(n log n) | O(n) |
| Line sweep | O(n log n) | O(n) |

---

## When to Use Which Approach

| Problem Type | Approach |
|--------------|----------|
| Merge overlapping | Sort by start, extend end |
| Count overlapping | Line sweep |
| Maximum non-overlapping | Sort by end, greedy |
| Minimum rooms | Min-heap or line sweep |
| Intersection | Two pointers |
| Insert new interval | Three-phase approach |

---

## Interview Tips

1. **Draw timeline**: Visualize intervals on number line
2. **State sorting strategy**: "I'll sort by start time because..."
3. **Define overlap**: Be precise about open/closed intervals
4. **Consider edge cases**: Empty input, single interval, all overlapping
5. **Mention line sweep**: Shows you know advanced technique

---

## Problems in This Category

| # | Problem | Key Technique |
|---|---------|---------------|
| 53 | Merge Intervals | Sort + extend |
| 54 | Insert Interval | Three-phase |
| 55 | Non-overlapping Intervals | Sort by end + greedy |
| 56 | Meeting Rooms II | Min-heap or line sweep |
