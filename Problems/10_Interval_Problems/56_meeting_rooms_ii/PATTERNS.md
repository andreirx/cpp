# Patterns to Recognize - Meeting Rooms II

## Pattern Category
**Event-Based Line Sweep / Min-Heap**

## Recognition Triggers

1. **"Minimum meeting rooms"** - Maximum concurrent meetings
2. **"Overlapping intervals"** - Count overlaps
3. **"Start and end times"** - Event-based thinking

## Two Approaches

### 1. Min-Heap Approach

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());

    priority_queue<int, vector<int>, greater<int>> endTimes;

    for (auto& interval : intervals) {
        if (!endTimes.empty() && endTimes.top() <= interval[0]) {
            endTimes.pop();  // Reuse room
        }
        endTimes.push(interval[1]);
    }

    return endTimes.size();
}
```

### 2. Line Sweep Approach

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    vector<pair<int, int>> events;
    for (auto& i : intervals) {
        events.push_back({i[0], 1});   // Start: +1
        events.push_back({i[1], -1});  // End: -1
    }

    sort(events.begin(), events.end(), [](auto& a, auto& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;  // End before start at same time
    });

    int rooms = 0, maxRooms = 0;
    for (auto& [time, delta] : events) {
        rooms += delta;
        maxRooms = max(maxRooms, rooms);
    }

    return maxRooms;
}
```

## Visual Example (Heap)

```
Intervals: [[0,30], [5,10], [15,20]]

Process [0,30]: heap = [30], rooms = 1
Process [5,10]: 30 > 5, need new room, heap = [10,30], rooms = 2
Process [15,20]: 10 <= 15, reuse, heap = [20,30], rooms = 2

Answer: 2
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Min-Heap | O(n log n) | O(n) |
| Line Sweep | O(n log n) | O(n) |

## When to Use Which?

- Min-Heap: Intuitive, simulates room allocation
- Line Sweep: More general, works for any "count at time X" problem

## Common Mistakes

1. **Sort order at same time**: Ends should process before starts
2. **Heap comparison**: Ends first (reuse room before allocating)
3. **Off-by-one**: `<=` vs `<` for room reuse

## Interview Discussion Points

1. **Two approaches - know both:**
   - Min-heap: Simulate room allocation
   - Line sweep: Count events
   - Both O(n log n), heap more intuitive

2. **Why min-heap works:**
   - Heap stores end times of active rooms
   - If earliest end <= new start, reuse that room
   - Otherwise allocate new room

3. **Line sweep intuition:**
   - +1 at each start, -1 at each end
   - Sort events, running sum = active meetings
   - Max sum = rooms needed

4. **Sort order at same time:**
   - End before start (process -1 before +1)
   - Otherwise count peak incorrectly
   - Critical edge case!

## C++11 Specific Notes

```cpp
#include <queue>
#include <vector>
#include <algorithm>

// Min-heap approach
std::priority_queue<int, std::vector<int>, std::greater<int>> endTimes;

// Add end time
endTimes.push(interval[1]);

// Check if can reuse room
if (!endTimes.empty() && endTimes.top() <= interval[0]) {
    endTimes.pop();  // Reuse this room
}

// Line sweep approach with structured binding (C++17, use .first/.second for C++11)
for (auto& [time, delta] : events) {
    rooms += delta;
}

// Lambda for custom sort (C++11)
std::sort(events.begin(), events.end(), [](auto& a, auto& b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second < b.second;  // End (-1) before start (+1)
});
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Min-Heap** | `priority_queue<int, vector<int>, greater<int>>` | Track earliest ending room |
| **Events** | `vector<pair<int, int>>` | (time, +1/-1) pairs |
| **Sorting** | `std::sort` with lambda | Custom event order |
| **Max** | `std::max` | Track maximum concurrent |

**Two patterns:** This problem demonstrates both heap simulation and line sweep. Know when to use each.

## Related Problems

- Meeting Rooms (can attend all?)
- Car Pooling
- Minimum Platforms (trains)
