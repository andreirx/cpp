# Meeting Rooms II

**Difficulty:** Medium
**Category:** Heap, Sorting

## Problem Statement
Given meeting times, find minimum number of conference rooms required.

## Key Insight
Sort by start time. Use min-heap to track room end times. If earliest room frees before new meeting, reuse it.

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    sort(intervals.begin(), intervals.end());
    priority_queue<int, vector<int>, greater<int>> pq;  // Min heap of end times

    pq.push(intervals[0][1]);

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] >= pq.top()) {
            pq.pop();  // Reuse room
        }
        pq.push(intervals[i][1]);
    }

    return pq.size();
}
```
