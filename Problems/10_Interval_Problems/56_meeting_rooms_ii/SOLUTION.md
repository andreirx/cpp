# Meeting Rooms II - Solution

## The Core Insight

Find the **maximum number of overlapping meetings** at any point in time. This equals the minimum rooms needed.

## Approach 1: Sweep Line (Event-Based)

### Why It Works

Create events for meeting starts (+1) and ends (-1). Sweep through time, tracking active meetings. Maximum at any point = rooms needed.

### Algorithm Steps

```
1. Create events: (time, +1 for start, -1 for end)
2. Sort events by time (process ends before starts at same time)
3. Sweep through, maintaining count of active meetings
4. Track maximum count
```

### Walkthrough Example

```
intervals = [[0,30], [5,10], [15,20]]

Events: (0,+1), (5,+1), (10,-1), (15,+1), (20,-1), (30,-1)
Sorted: (0,+1), (5,+1), (10,-1), (15,+1), (20,-1), (30,-1)

count = 0
(0,+1): count = 1, max = 1
(5,+1): count = 2, max = 2
(10,-1): count = 1
(15,+1): count = 2, max = 2
(20,-1): count = 1
(30,-1): count = 0

Answer: 2 rooms
```

## Approach 2: Two Sorted Arrays

Sort starts and ends separately:

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    vector<int> starts, ends;
    for (auto& i : intervals) {
        starts.push_back(i[0]);
        ends.push_back(i[1]);
    }
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());

    int rooms = 0, endPtr = 0;
    for (int start : starts) {
        if (start < ends[endPtr]) {
            rooms++;  // Need new room
        } else {
            endPtr++;  // Reuse a room that just freed up
        }
    }
    return rooms;
}
```

## Approach 3: Min-Heap

Track when each room becomes free. Allocate new room if no room is free when meeting starts.

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());

    priority_queue<int, vector<int>, greater<int>> endTimes;

    for (auto& interval : intervals) {
        if (!endTimes.empty() && endTimes.top() <= interval[0]) {
            endTimes.pop();  // Room freed, reuse it
        }
        endTimes.push(interval[1]);  // Book room until end time
    }

    return endTimes.size();
}
```

## Complexity Analysis

| Approach | Time | Space |
|----------|------|-------|
| Sweep Line | O(n log n) | O(n) |
| Two Arrays | O(n log n) | O(n) |
| Min-Heap | O(n log n) | O(n) |

All equivalent asymptotically.

## C++ Implementation (Sweep Line)

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    map<int, int> events;  // time -> delta

    for (auto& i : intervals) {
        events[i[0]]++;   // Start: need room
        events[i[1]]--;   // End: free room
    }

    int rooms = 0, maxRooms = 0;
    for (auto& [time, delta] : events) {
        rooms += delta;
        maxRooms = max(maxRooms, rooms);
    }

    return maxRooms;
}
```

Using `map` automatically sorts by time and handles same-time events correctly (ends processed with starts, net effect correct).

## Edge Cases

1. **No meetings**: Return 0
2. **No overlaps**: Return 1
3. **All overlap**: Return n
4. **Back-to-back**: [0,5],[5,10] → 1 room (5 ends before 5 starts? Depends on problem definition)

## Why Process Ends Before Starts at Same Time?

If meeting ends at time 10 and another starts at 10, typically the room is freed before new meeting:
- Process (10,-1) before (10,+1)
- Room count: -1 then +1 = net 0 change (reuse room)

Using `map<int,int>` with cumulative delta handles this naturally.
