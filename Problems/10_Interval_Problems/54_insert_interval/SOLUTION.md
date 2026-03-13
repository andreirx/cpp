# Insert Interval - Solution

## The Core Insight

The sorted intervals divide into three groups:
1. Intervals entirely before new interval
2. Intervals overlapping with new interval (merge)
3. Intervals entirely after new interval

## Approach: Three-Phase Processing

### Algorithm Steps

```
1. Add all intervals ending before new interval starts
2. Merge all overlapping intervals with new interval
3. Add all intervals starting after new interval ends
```

### Detailed Steps

```
result = []
i = 0

// Phase 1: Before new interval
While i < n AND intervals[i].end < newInterval.start:
  result.add(intervals[i])
  i++

// Phase 2: Overlapping - merge
While i < n AND intervals[i].start <= newInterval.end:
  newInterval.start = min(newInterval.start, intervals[i].start)
  newInterval.end = max(newInterval.end, intervals[i].end)
  i++
result.add(newInterval)

// Phase 3: After new interval
While i < n:
  result.add(intervals[i])
  i++

Return result
```

### Walkthrough Example

```
intervals = [[1,3],[6,9]], newInterval = [2,5]

Phase 1: [1,3].end=3 >= 2=newInterval.start → stop
Phase 2: [1,3] overlaps [2,5]
         merge: [min(1,2), max(3,5)] = [1,5]
         [6,9] doesn't overlap (6 > 5) → stop
         Add [1,5] to result
Phase 3: Add [6,9]

Result: [[1,5], [6,9]]
```

## Complexity Analysis

**Time: O(n)** - single pass

**Space: O(n)** for result

## C++ Implementation

```cpp
vector<vector<int>> insert(vector<vector<int>>& intervals,
                           vector<int>& newInterval) {
    vector<vector<int>> result;
    int i = 0, n = intervals.size();

    // Phase 1: Before
    while (i < n && intervals[i][1] < newInterval[0]) {
        result.push_back(intervals[i++]);
    }

    // Phase 2: Merge overlapping
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        i++;
    }
    result.push_back(newInterval);

    // Phase 3: After
    while (i < n) {
        result.push_back(intervals[i++]);
    }

    return result;
}
```

## Edge Cases

1. **Empty intervals**: Return [newInterval]
2. **Insert at beginning**: newInterval.end < intervals[0].start
3. **Insert at end**: newInterval.start > intervals[n-1].end
4. **Merge all**: newInterval spans entire range
5. **No overlap**: Insert in correct position

## Why Three Phases?

Clear separation of logic:
- Phase 1: no modification needed
- Phase 2: merging logic isolated
- Phase 3: no modification needed

This is cleaner than checking conditions in every iteration.

## Visual Representation

```
intervals: |--| |---| |--|    |---|
           1,2  4,6   8,10   15,18

newInterval:    |-------|
                3,12

Phase 1: [1,2] (before 3)
Phase 2: merge [4,6], [8,10] with [3,12] → [3,12]
Phase 3: [15,18]

Result: |--|  |-------|    |---|
        1,2   3,12        15,18
```
