# Patterns to Recognize - Insert Interval

## Pattern Category
**Three-Phase Processing**

## Recognition Triggers

1. **"Insert new interval"** - Into sorted list
2. **"Non-overlapping"** - Already sorted
3. **"Merge if overlap"** - Handle overlapping case

## Key Insight

Process in three phases:
1. All intervals ending before new starts
2. All overlapping intervals (merge them)
3. All intervals starting after new ends

## The Template

```cpp
vector<vector<int>> insert(vector<vector<int>>& intervals,
                           vector<int> newInterval) {
    vector<vector<int>> result;
    int i = 0, n = intervals.size();

    // Phase 1: Add intervals ending before newInterval starts
    while (i < n && intervals[i][1] < newInterval[0]) {
        result.push_back(intervals[i++]);
    }

    // Phase 2: Merge overlapping intervals
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        i++;
    }
    result.push_back(newInterval);

    // Phase 3: Add remaining intervals
    while (i < n) {
        result.push_back(intervals[i++]);
    }

    return result;
}
```

## Visual Example

```
intervals = [[1,3], [6,9]], newInterval = [2,5]

Phase 1: [1,3] ends at 3 >= 2 → not added
Phase 2: [1,3] overlaps → merge to [1,5]
         [6,9] starts at 6 > 5 → stop merging
         Add [1,5]
Phase 3: Add [6,9]

Result: [[1,5], [6,9]]
```

## Time & Space Complexity

- Time: O(n)
- Space: O(n) for result

## Why Three Phases?

Clean logic separation:
1. Before: No overlap possible
2. During: All overlapping, merge
3. After: No overlap possible

## Common Mistakes

1. **Overlap condition**: `intervals[i][0] <= newInterval[1]` not `<`
2. **Merging direction**: Update newInterval, not intervals[i]
3. **Edge cases**: Empty input, insert at beginning/end

## Interview Discussion Points

1. **Why three phases?**
   - Clean separation of logic
   - Each phase has simple condition
   - Easy to reason about correctness

2. **What's the overlap condition?**
   - Two intervals [a,b] and [c,d] overlap if a ≤ d && c ≤ b
   - After sorting by start, simplifies to c ≤ b
   - Phase 2: `intervals[i][0] <= newInterval[1]`

3. **Alternative: binary search?**
   - Find insertion point in O(log n)
   - But still O(n) for merge and rebuild
   - Linear scan is simpler and same overall

4. **Edge cases?**
   - Empty intervals list
   - Insert at beginning (no phase 1)
   - Insert at end (no phase 2, 3)
   - New interval contains all

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::min, std::max

// Modifying newInterval during merge
while (i < n && intervals[i][0] <= newInterval[1]) {
    newInterval[0] = std::min(newInterval[0], intervals[i][0]);
    newInterval[1] = std::max(newInterval[1], intervals[i][1]);
    i++;
}
result.push_back(newInterval);

// Using auto for cleaner syntax
for (auto& interval : intervals) {
    result.push_back(interval);
}

// Move semantics (C++11) for efficiency
result.push_back(std::move(intervals[i]));
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Result** | `std::vector<std::vector<int>>` | Dynamic 2D array |
| **Min/Max** | `std::min`, `std::max` | Merge bounds |
| **Move** | `std::move` | Efficient element transfer (optional) |
| **Iteration** | Index-based `i++` | Need to track position |

## Related Problems

- Merge Intervals
- Non-overlapping Intervals
- Interval List Intersections
