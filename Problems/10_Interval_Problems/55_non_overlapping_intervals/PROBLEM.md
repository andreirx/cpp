# Non-overlapping Intervals

**Difficulty:** Medium
**Category:** Greedy, Sorting

## Problem Statement
Given intervals, return minimum number of intervals to remove for non-overlapping.

## Key Insight
Greedy: Keep the interval that ends earliest. Equivalent to finding max non-overlapping.

```cpp
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by end time
    sort(intervals.begin(), intervals.end(),
         [](const vector<int>& a, const vector<int>& b) {
             return a[1] < b[1];
         });

    int count = 0;
    int prevEnd = intervals[0][1];

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] < prevEnd) {
            count++;  // Overlaps, remove this one
        } else {
            prevEnd = intervals[i][1];
        }
    }
    return count;
}
```
