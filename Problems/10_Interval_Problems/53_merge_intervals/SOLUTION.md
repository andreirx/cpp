# Merge Intervals - Solution

## The Core Insight

Sort intervals by start time. Then scan linearly: if current interval overlaps with previous, merge; otherwise, start new interval.

## What is Overlapping?

Intervals [a, b] and [c, d] overlap if c ≤ b (second starts before first ends).
After sorting by start: we only check if current.start ≤ last.end.

## Approach: Sort + Linear Scan

### Algorithm Steps

```
1. Sort intervals by start time
2. Initialize result with first interval
3. For each remaining interval:
   a. If interval.start <= result.last.end:  // Overlaps
      - Extend: result.last.end = max(result.last.end, interval.end)
   b. Else:
      - Add interval to result
4. Return result
```

### Walkthrough Example

```
intervals = [[1,3], [2,6], [8,10], [15,18]]

After sort: [[1,3], [2,6], [8,10], [15,18]]

result = [[1,3]]

[2,6]: 2 <= 3 → overlap, extend: result = [[1,6]]
[8,10]: 8 > 6 → no overlap, add: result = [[1,6], [8,10]]
[15,18]: 15 > 10 → no overlap, add: result = [[1,6], [8,10], [15,18]]
```

## Complexity Analysis

**Time: O(n log n)** for sorting, O(n) for scanning

**Space: O(n)** for result (O(log n) for sorting)

## C++ Implementation

```cpp
vector<vector<int>> merge(vector<vector<int>>& intervals) {
    if (intervals.empty()) return {};

    sort(intervals.begin(), intervals.end());

    vector<vector<int>> result;
    result.push_back(intervals[0]);

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] <= result.back()[1]) {
            result.back()[1] = max(result.back()[1], intervals[i][1]);
        } else {
            result.push_back(intervals[i]);
        }
    }

    return result;
}
```

## Edge Cases

1. **Single interval**: Return as-is
2. **All overlapping**: [[1,4],[2,5],[3,6]] → [[1,6]]
3. **None overlapping**: [[1,2],[3,4],[5,6]] → unchanged
4. **Nested intervals**: [[1,10],[2,3]] → [[1,10]]
5. **Same start**: [[1,3],[1,5]] → [[1,5]]

## Why Sort by Start?

After sorting by start time:
- We process intervals left to right
- Each interval only needs to check against the previous merged interval
- No need for complex multi-interval comparison

## Variant: Meeting Point

If asked "what's the maximum number of overlapping intervals at any point?", see Meeting Rooms II (sweep line).

## Visual Representation

```
Before merge:
|-------|        [1,3]
  |----------|   [2,6]
              |---|  [8,10]
                      |---| [15,18]

After merge:
|----------|     [1,6]
            |---|  [8,10]
                    |---| [15,18]
```
