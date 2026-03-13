# Patterns to Recognize - Non-overlapping Intervals

## Pattern Category
**Greedy Interval Scheduling**

## Recognition Triggers

1. **"Minimum intervals to remove"** - Optimization
2. **"Non-overlapping"** - Interval problem
3. **"Keep maximum intervals"** - Equivalent to minimum removal

## Key Insight: Activity Selection

Classic greedy: sort by END time, greedily select earliest ending.
Intervals NOT selected = minimum to remove.

## The Template

```cpp
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end(),
         [](auto& a, auto& b) { return a[1] < b[1]; });

    int kept = 0;
    int lastEnd = INT_MIN;

    for (auto& interval : intervals) {
        if (interval[0] >= lastEnd) {
            kept++;
            lastEnd = interval[1];
        }
    }

    return intervals.size() - kept;
}
```

## Why Sort by End Time?

Earliest end time gives maximum room for future intervals.

```
Consider: [1,4], [2,3], [3,5]

Sort by end: [2,3], [1,4], [3,5]
Keep [2,3], then [3,5] → keep 2

Sort by start: [1,4], [2,3], [3,5]
Keep [1,4], can't keep others → keep 1

End time sorting is optimal!
```

## Visual Example

```
Intervals: [[1,2], [2,3], [3,4], [1,3]]

Sort by end: [[1,2], [2,3], [1,3], [3,4]]

[1,2]: 1 >= -∞, keep, lastEnd=2
[2,3]: 2 >= 2, keep, lastEnd=3
[1,3]: 1 < 3, skip
[3,4]: 3 >= 3, keep, lastEnd=4

Kept 3, remove 1
```

## Time & Space Complexity

- Time: O(n log n) for sorting
- Space: O(log n) for sort

## Common Mistakes

1. **Sorting by start instead of end**: Suboptimal
2. **Counting removed vs kept**: `n - kept` is easier
3. **Equality handling**: `>=` for non-overlapping (touching is OK)

## Interview Discussion Points

1. **Why sort by end time?**
   - Earliest end leaves most room for future intervals
   - Classic activity selection / greedy
   - Sorting by start doesn't work!

2. **Proof of greedy correctness?**
   - Exchange argument: if optimal doesn't take earliest-ending, we can swap without harm
   - At every step, our choice is at least as good

3. **Alternative: count overlaps?**
   - Could sort by start and count conflicts
   - Less intuitive, more error-prone
   - Activity selection is cleaner

4. **Edge case: touching intervals?**
   - [1,2] and [2,3] don't overlap (can keep both)
   - Use `>=` not `>` in condition

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::sort
#include <climits>    // INT_MIN

// Sort by end time using lambda (C++11)
std::sort(intervals.begin(), intervals.end(),
    [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[1] < b[1];  // Sort by end (index 1)
    });

// C++14 auto parameters (cleaner)
// [](auto& a, auto& b) { return a[1] < b[1]; }

// Track last selected interval's end
int lastEnd = INT_MIN;  // Or: intervals[0][1] after selecting first

// Return removed count
return intervals.size() - kept;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Sorting** | `std::sort` with lambda | Custom comparator for end time |
| **Container** | `std::vector<std::vector<int>>` | Intervals as pairs |
| **Initial** | `INT_MIN` | Handle first interval cleanly |
| **Size** | `intervals.size()` | Calculate removed count |

**Greedy insight:** Activity selection is a fundamental greedy algorithm. Sort by END time, not start time.

## Related Problems

- Merge Intervals
- Meeting Rooms
- Minimum Number of Arrows to Burst Balloons
