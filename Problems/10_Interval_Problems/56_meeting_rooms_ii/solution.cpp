/*******************************************************************************
 * MEETING ROOMS II - Minimum Conference Rooms Required
 * LeetCode 253 - Medium
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Maximum number of SIMULTANEOUSLY ACTIVE meetings = minimum rooms needed.
 *
 * Two equivalent approaches:
 * 1. MIN-HEAP: Track ongoing meeting end times, reuse rooms when freed
 * 2. SWEEP LINE: Count overlapping meetings at each time point
 *
 * Both find the maximum "stack height" of overlapping intervals.
 *
 * ==============================================================================
 * UNDER THE HOOD: Approach 1 - Min-Heap
 * ==============================================================================
 *
 * INTUITION: Simulate a greedy room allocator.
 *
 * Sort meetings by start time (process in chronological order).
 * Min-heap stores end times of ongoing meetings (smallest end = soonest to free).
 *
 * For each meeting:
 *   1. Check if earliest-ending meeting has finished (heap.top() <= start)
 *      If yes: reuse that room (pop from heap)
 *      If no:  allocate new room
 *   2. Add current meeting's end time to heap
 *
 * Heap size = number of rooms in use.
 *
 * WHY SORT BY START?
 * - We process meetings as they arrive
 * - When meeting M arrives, we check if any previous meeting has ended
 * - This is the natural chronological simulation
 *
 * WHY MIN-HEAP?
 * - We need the EARLIEST ending meeting (most likely to free a room)
 * - Priority queue with min-heap gives O(log n) access to minimum
 *
 * ==============================================================================
 * UNDER THE HOOD: Approach 2 - Sweep Line (Line Sweep)
 * ==============================================================================
 *
 * INTUITION: Convert intervals to events, sweep through time.
 *
 * Create events:
 *   - Meeting START: +1 (room needed)
 *   - Meeting END:   -1 (room freed)
 *
 * Sort events by time. Process in order, track running sum.
 * Maximum sum = maximum simultaneous meetings.
 *
 * TIE-BREAKING:
 * When start and end happen at same time: process END first.
 * Why? If meeting A ends at 10 and meeting B starts at 10,
 * B can reuse A's room. So END (-1) before START (+1).
 *
 * Example: [[0,10], [10,20]]
 *   Events: (0, +1), (10, -1), (10, +1), (20, -1)
 *   After sort with tie-break: (0, +1), (10, -1), (10, +1), (20, -1)
 *   Sweep: 0 -> 1 -> 0 -> 1 -> 0
 *   Max = 1 room (correct: meetings don't overlap)
 *
 * Without tie-break: max might be 2 (incorrect).
 *
 * ==============================================================================
 * ALGORITHM COMPARISON
 * ==============================================================================
 *
 * MIN-HEAP APPROACH:
 *   - More intuitive (simulates room allocation)
 *   - Time: O(n log n) sort + O(n log n) heap operations
 *   - Space: O(n) for heap
 *
 * SWEEP LINE APPROACH:
 *   - More general (works for any "count overlaps" problem)
 *   - Time: O(n log n) sort + O(n) sweep
 *   - Space: O(n) for events
 *
 * Both are O(n log n) overall.
 *
 * ==============================================================================
 * WALKTHROUGH: Min-Heap
 * ==============================================================================
 *
 * Input: [[0,30], [5,10], [15,20]]
 * Sorted by start: [[0,30], [5,10], [15,20]]
 *
 * [0,30]: heap empty, allocate room. heap = [30]. rooms = 1
 * [5,10]: heap.top()=30 > 5 (not freed), allocate. heap = [10,30]. rooms = 2
 * [15,20]: heap.top()=10 <= 15 (freed!), reuse. pop 10, push 20.
 *          heap = [20,30]. rooms still 2
 *
 * Result: 2 rooms
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Both approaches:
 *   Time:  O(n log n)
 *   Space: O(n)
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. Min-heap for tracking "earliest expiring" resource
 * 2. Sweep line for counting overlaps at any point in time
 * 3. Event-based thinking: convert intervals to point events
 * 4. Greedy resource allocation with sorting
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>

// ==============================================================================
// APPROACH 1: Min-Heap (Greedy Room Allocation)
// ==============================================================================
int minMeetingRooms(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by start time - process meetings as they arrive
    std::sort(intervals.begin(), intervals.end());

    std::cout << "\n=== SORTED BY START TIME ===\n";
    for (const auto& i : intervals) {
        std::cout << "  [" << i[0] << ", " << i[1] << "]\n";
    }

    // Min-heap stores END TIMES of ongoing meetings
    // top() = earliest ending meeting (first to free a room)
    // std::greater<int> makes it a min-heap (default is max-heap)
    std::priority_queue<int, std::vector<int>, std::greater<int>> endTimes;

    std::cout << "\n=== MIN-HEAP APPROACH ===\n";
    std::cout << "Heap stores end times of ongoing meetings\n\n";

    for (const auto& interval : intervals) {
        int start = interval[0];
        int end = interval[1];

        std::cout << "Meeting [" << start << ", " << end << "]:\n";

        // Check if earliest-ending meeting has finished
        // If heap.top() <= start, that meeting is done, room is free
        if (!endTimes.empty() && endTimes.top() <= start) {
            std::cout << "  Room freed at " << endTimes.top() << " <= " << start << " (start)\n";
            std::cout << "  Reuse room!\n";
            endTimes.pop();  // Remove finished meeting
        } else {
            std::cout << "  Need new room\n";
        }

        // Add current meeting's end time
        // (either to reused room or new room)
        endTimes.push(end);

        // Debug: show heap contents
        std::priority_queue<int, std::vector<int>, std::greater<int>> temp = endTimes;
        std::cout << "  Heap (end times): [";
        bool first = true;
        while (!temp.empty()) {
            if (!first) std::cout << ", ";
            std::cout << temp.top();
            temp.pop();
            first = false;
        }
        std::cout << "] -> " << endTimes.size() << " rooms\n\n";
    }

    // Heap size = number of rooms currently in use
    // This is also the maximum we ever needed
    return endTimes.size();
}

// ==============================================================================
// APPROACH 2: Sweep Line (Event-Based)
// ==============================================================================
int minMeetingRoomsSweep(std::vector<std::vector<int>>& intervals) {
    // Convert intervals to events
    // Each interval [start, end] becomes two events:
    //   (start, +1): meeting starts, need a room
    //   (end, -1):   meeting ends, room freed
    std::vector<std::pair<int, int>> events;

    for (const auto& i : intervals) {
        events.push_back({i[0], 1});   // Start event: +1
        events.push_back({i[1], -1});  // End event: -1
    }

    // Sort by time
    // TIE-BREAKING: When times are equal, process ends (-1) before starts (+1)
    // This allows room reuse when meeting A ends exactly when meeting B starts
    // C++14 allows generic lambdas: [](const auto& a, const auto& b)
    // C++11 requires explicit types:
    std::sort(events.begin(), events.end(),
              [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                  if (a.first != b.first) return a.first < b.first;
                  return a.second < b.second;  // -1 comes before +1
              });

    std::cout << "\n=== LINE SWEEP APPROACH ===\n";

    int rooms = 0, maxRooms = 0;

    // Sweep through events in time order
    for (const auto& e : events) {
        rooms += e.second;  // +1 for start, -1 for end
        maxRooms = std::max(maxRooms, rooms);

        std::cout << "Time " << e.first << ": " << (e.second == 1 ? "start" : "end")
                  << " -> rooms = " << rooms << "\n";
    }

    return maxRooms;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<std::vector<int>> intervals(n, std::vector<int>(2));
    for (int i = 0; i < n; ++i) {
        fin >> intervals[i][0] >> intervals[i][1];
    }

    std::cout << "=== MEETING ROOMS II ===\n";
    std::cout << "Meetings:\n";
    for (const auto& i : intervals) {
        std::cout << "  [" << i[0] << ", " << i[1] << "]\n";
    }

    // Copy for second approach (first approach modifies order)
    auto copy = intervals;

    int result1 = minMeetingRooms(intervals);
    int result2 = minMeetingRoomsSweep(copy);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Minimum rooms (heap): " << result1 << "\n";
    std::cout << "Minimum rooms (sweep): " << result2 << "\n";

    return 0;
}
