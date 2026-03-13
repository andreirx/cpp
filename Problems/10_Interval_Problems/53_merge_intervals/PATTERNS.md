# Patterns to Recognize - Merge Intervals

## Pattern Category
**Sorting + Linear Scan**

## Recognition Triggers

1. **"Overlapping intervals"** - Interval problem
2. **"Merge"** - Combine overlapping
3. **"Given intervals"** - Sort first

## Key Insight

Sort by start time. Then iterate: if current overlaps with last merged, extend; otherwise start new interval.

## The Template

```cpp
vector<vector<int>> merge(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());

    vector<vector<int>> merged;

    for (auto& interval : intervals) {
        if (merged.empty() || merged.back()[1] < interval[0]) {
            // No overlap, add new interval
            merged.push_back(interval);
        } else {
            // Overlap, merge by extending end
            merged.back()[1] = max(merged.back()[1], interval[1]);
        }
    }

    return merged;
}
```

## Visual Example

```
Input: [[1,3], [2,6], [8,10], [15,18]]

After sort: [[1,3], [2,6], [8,10], [15,18]]

Process [1,3]: merged = [[1,3]]
Process [2,6]: 2 <= 3 (overlap), merged = [[1,6]]
Process [8,10]: 8 > 6 (no overlap), merged = [[1,6], [8,10]]
Process [15,18]: 15 > 10, merged = [[1,6], [8,10], [15,18]]
```

## Overlap Condition

Two intervals [a, b] and [c, d] overlap if:
```
a <= d && c <= b
```

After sorting by start (a <= c), just check:
```
c <= b  (or interval[0] <= merged.back()[1])
```

## Time & Space Complexity

- Time: O(n log n) for sorting
- Space: O(n) for result (O(log n) for sort)

## Common Mistakes

1. **Forgetting to sort**: Must sort by start time first
2. **Checking wrong overlap condition**: After sort, only check start vs prev end
3. **Updating end correctly**: Take max, not just assign

## Interview Discussion Points

1. **Why sort first?**
   - After sorting by start, we only check against previous interval
   - Without sort: O(n²) to check all pairs
   - With sort: O(n log n) + O(n) = O(n log n)

2. **What if sorted by end instead?**
   - Doesn't simplify the problem
   - [1,5], [2,3], [4,6] - sorting by end doesn't help

3. **Alternative: Line Sweep?**
   - Mark +1 at start, -1 at end
   - Merge when count > 1
   - More complex, same complexity

4. **Timeline editing features connection:**
   - Creative Cloud tools have timelines
   - Merging clips, effects, layers = interval merging

## C++11 Specific Notes

```cpp
// Sort with default comparator (C++11)
#include <vector>
#include <algorithm>

// vector<vector<int>> sorts lexicographically by default
// First compares [0], then [1] if equal
std::sort(intervals.begin(), intervals.end());

// Custom comparator (if needed)
std::sort(intervals.begin(), intervals.end(),
    [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[0] < b[0];  // Sort by start
    });

// Range-based for with reference (C++11)
for (auto& interval : intervals) { }

// back() and push_back for result building
merged.push_back(interval);
merged.back()[1] = std::max(merged.back()[1], interval[1]);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Container** | `std::vector<std::vector<int>>` | Dynamic 2D array |
| **Sorting** | `std::sort` | O(n log n) introsort |
| **Default Compare** | Lexicographic | Works for intervals |
| **Lambda** | `[](auto& a, auto& b)` | Custom comparator (C++14, use explicit types in C++11) |
| **Result Building** | `push_back`, `back()` | Efficient append and access |

## Related Problems

- Insert Interval
- Non-overlapping Intervals
- Meeting Rooms
- Meeting Rooms II
