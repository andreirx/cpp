# Range Module - Patterns

## Pattern Category
**Interval Map with Merge/Split**: Use `std::map` for ordered interval management

---

## Recognition Triggers

| Trigger | Why This Pattern |
|---------|------------------|
| "Track ranges/intervals dynamically" | Interval map |
| "Add/remove ranges with merge" | Need ordered container |
| "Query if range fully covered" | Interval lookup |
| "O(log n) range operations" | std::map with upper_bound |

---

## The Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    RangeModule                          │
├─────────────────────────────────────────────────────────┤
│  intervals: std::map<int, int>  (start → end)           │
│                                                         │
│  Example state:                                         │
│    {10 → 20, 30 → 40, 50 → 100}                         │
│                                                         │
│  Represents: [10,20), [30,40), [50,100)                 │
│                                                         │
│  Invariant: No overlapping or touching intervals        │
│    ✓ [10,20) and [30,40) - gap between them             │
│    ✗ [10,20) and [15,30) - would be merged              │
│    ✗ [10,20) and [20,30) - would be merged (touching)   │
└─────────────────────────────────────────────────────────┘
```

---

## Algorithm: AddRange

```cpp
void addRange(int left, int right) {
    // 1. Find first interval that might overlap (starts after left)
    auto it = intervals.upper_bound(left);

    // 2. Check previous interval for overlap
    if (it != intervals.begin()) {
        auto prev = std::prev(it);
        if (prev->second >= left) {  // Overlaps or touches
            left = prev->first;      // Extend left boundary
            right = std::max(right, prev->second);
            intervals.erase(prev);
        }
    }

    // 3. Merge with all overlapping intervals to the right
    while (it != intervals.end() && it->first <= right) {
        right = std::max(right, it->second);
        it = intervals.erase(it);
    }

    // 4. Insert merged interval
    intervals[left] = right;
}
```

---

## Algorithm: QueryRange

```cpp
bool queryRange(int left, int right) {
    // Find first interval starting > left
    auto it = intervals.upper_bound(left);

    // If no interval starts <= left, query fails
    if (it == intervals.begin()) return false;

    // Check if previous interval fully covers [left, right)
    auto prev = std::prev(it);
    return prev->second >= right;
}
```

---

## Algorithm: RemoveRange

```cpp
void removeRange(int left, int right) {
    auto it = intervals.upper_bound(left);

    // Handle previous interval (might need trimming or splitting)
    if (it != intervals.begin()) {
        auto prev = std::prev(it);
        if (prev->second > left) {
            int originalEnd = prev->second;
            prev->second = left;  // Trim to [start, left)

            if (originalEnd > right) {
                // Split: also need [right, originalEnd)
                intervals[right] = originalEnd;
                return;  // No more intervals to process
            }
        }
    }

    // Remove/trim intervals that start within [left, right)
    while (it != intervals.end() && it->first < right) {
        if (it->second <= right) {
            // Fully covered, remove
            it = intervals.erase(it);
        } else {
            // Partially covered, trim left side
            int end = it->second;
            intervals.erase(it);
            intervals[right] = end;
            break;
        }
    }
}
```

---

## Visual Walkthrough

```
Initial: {10→30}  represents [10, 30)

addRange(25, 40):
  - prev interval [10,30) overlaps (30 >= 25)
  - Merge: left=10, right=max(40,30)=40
  - Result: {10→40}

removeRange(15, 35):
  - [10,40) overlaps with removal
  - Trim: [10,40) becomes [10,15)
  - originalEnd=40 > right=35, so split
  - Add: [35,40)
  - Result: {10→15, 35→40}

queryRange(10, 15):
  - upper_bound(10) → points to {35→40}
  - prev is {10→15}
  - prev->second (15) >= right (15) ✓
  - Return true
```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| addRange | O(n) worst, O(log n) amortized | O(1) |
| queryRange | O(log n) | O(1) |
| removeRange | O(n) worst, O(log n) amortized | O(1) |
| Total space | - | O(n) |

Note: n = number of disjoint intervals (not range values)

---

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Interval storage** | `std::map<int, int>` | Ordered, O(log n) lookup |
| **Find position** | `upper_bound()` | Find insertion point |
| **Merge/split** | `erase()`, `insert()` | Modify intervals |

---

## Interview Discussion Points

1. **Why map, not unordered_map?**
   - Need ordering for interval operations
   - upper_bound requires sorted keys

2. **Why half-open intervals `[left, right)`?**
   - Easier to handle adjacency (no off-by-one)
   - Standard in CS (C++ iterators, Python ranges)

3. **How to handle overlapping adds efficiently?**
   - Amortized analysis: each interval created is deleted at most once
   - Total work across all operations is O(n log n)

---

## Related Problems

- Merge Intervals (simpler, static)
- Insert Interval (single insertion)
- Meeting Rooms II (counting overlaps)
- My Calendar I/II/III (booking with conflict detection)
