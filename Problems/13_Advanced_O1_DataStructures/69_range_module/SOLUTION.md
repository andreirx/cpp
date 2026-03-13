# Range Module - Solution

## The Core Insight

Use an **ordered map** (std::map) to store non-overlapping intervals. Key = start, Value = end. Merge/split intervals on add/remove operations.

## Data Structure Design

```cpp
map<int, int> intervals;  // start → end, non-overlapping, sorted by start
```

## Operations

### AddRange(left, right)

```
1. Find intervals that could overlap with [left, right]
2. Merge all overlapping intervals into one
3. Insert the merged interval
```

Key steps:
- Find first interval starting after left: `upper_bound(left)`
- Check previous interval for overlap
- Merge all overlapping intervals

### QueryRange(left, right)

```
1. Find interval that could contain [left, right]
2. Check if it fully covers [left, right]
```

### RemoveRange(left, right)

```
1. Find intervals overlapping with [left, right]
2. Split intervals at boundaries
3. Remove covered portions
```

## Complexity Analysis

**AddRange: O(n)** worst case (merge all intervals), O(log n) typical

**QueryRange: O(log n)**

**RemoveRange: O(n)** worst case, O(log n) typical

**Space: O(n)** where n = number of disjoint intervals

## C++ Implementation

```cpp
class RangeModule {
    map<int, int> intervals;  // start → end

public:
    void addRange(int left, int right) {
        auto it = intervals.upper_bound(left);

        // Check previous interval
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second >= left) {
                left = prev->first;
                right = max(right, prev->second);
                it = intervals.erase(prev);
            }
        }

        // Merge overlapping intervals
        while (it != intervals.end() && it->first <= right) {
            right = max(right, it->second);
            it = intervals.erase(it);
        }

        intervals[left] = right;
    }

    bool queryRange(int left, int right) {
        auto it = intervals.upper_bound(left);
        if (it == intervals.begin()) return false;
        --it;
        return it->second >= right;
    }

    void removeRange(int left, int right) {
        auto it = intervals.upper_bound(left);

        // Handle previous interval
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second > left) {
                int origEnd = prev->second;
                prev->second = left;  // Trim to left

                if (origEnd > right) {
                    intervals[right] = origEnd;  // Split: right part
                    return;
                }
            }
        }

        // Remove fully covered intervals, trim partial
        while (it != intervals.end() && it->first < right) {
            if (it->second <= right) {
                it = intervals.erase(it);
            } else {
                int end = it->second;
                intervals.erase(it);
                intervals[right] = end;
                break;
            }
        }
    }
};
```

## Walkthrough Example

```
addRange(10, 20)
intervals = {10: 20}

addRange(25, 30)
intervals = {10: 20, 25: 30}

queryRange(10, 14) → interval [10,20) covers [10,14) → true
queryRange(13, 25) → [10,20) doesn't cover up to 25 → false

addRange(15, 25)
Merge [10,20) and [15,25) → [10,25)
Then merge with [25,30) → [10,30)
intervals = {10: 30}
```

## Key Insight: Interval Boundaries

When removing [left, right) from existing interval [a, b):
- If left > a: Keep [a, left)
- If right < b: Keep [right, b)
- May result in split (one interval becomes two)

## Alternative: Segment Tree

For more operations or higher performance:
- Segment tree with lazy propagation
- O(log n) for all operations
- More complex implementation

---

# TECH LEAD ESCALATION

## The Interview Trap: Iterator Invalidation in std::map

**Problem: Erasing while iterating**

```cpp
void removeRange(int left, int right) {
    for (auto it = intervals.begin(); it != intervals.end(); ++it) {
        if (overlaps(it, left, right)) {
            intervals.erase(it);  // INVALIDATES it!
            // ++it in loop header is now UB
        }
    }
}
```

**Correct pattern: erase returns next valid iterator**

```cpp
while (it != intervals.end() && overlaps(it, left, right)) {
    it = intervals.erase(it);  // erase returns next iterator
}
```

**Or pre-collect, then erase:**

```cpp
vector<int> toErase;
for (auto& [start, end] : intervals) {
    if (overlaps(...)) toErase.push_back(start);
}
for (int key : toErase) {
    intervals.erase(key);
}
```

## Memory Layout: std::map Node Overhead

**Each map entry:**
```
struct __rb_tree_node {
    __rb_tree_node* parent;  // 8 bytes
    __rb_tree_node* left;    // 8 bytes
    __rb_tree_node* right;   // 8 bytes
    char color;              // 1 byte + padding
    pair<int, int> value;    // 8 bytes
};
// Total: ~40 bytes per interval
```

**Production optimization for dense intervals:**

```cpp
class RangeModuleFlat {
    vector<int> boundaries;  // Sorted list of boundary points
    // Odd indices: interval starts, Even indices: interval ends

    // [1, 5, 10, 20] means intervals [1,5), [10,20)

    void addRange(int left, int right) {
        // Binary search to find position
        // Merge adjacent boundaries
    }
};
```

More cache-friendly, but insert/delete is O(n) due to shifting.

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentRangeModule {
    std::mutex mtx;
    RangeModule rm;

    void addRange(int left, int right) {
        std::lock_guard<std::mutex> lock(mtx);
        rm.addRange(left, right);
    }
};
```

### Level 2: Reader-Writer Lock
```cpp
class ConcurrentRangeModule {
    std::shared_mutex mtx;

    bool queryRange(int left, int right) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return rm.queryRange(left, right);  // Read-only
    }

    void addRange(int left, int right) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        rm.addRange(left, right);  // Write
    }
};
```

### Level 3: Copy-on-Write for Read-Heavy
```cpp
class COWRangeModule {
    shared_ptr<const map<int,int>> intervals;
    std::mutex writeMtx;

    bool queryRange(int left, int right) {
        auto snapshot = atomic_load(&intervals);  // Lock-free read
        return queryInMap(*snapshot, left, right);
    }

    void addRange(int left, int right) {
        std::lock_guard<std::mutex> lock(writeMtx);
        auto newMap = make_shared<map<int,int>>(*intervals);
        // Modify newMap
        atomic_store(&intervals, newMap);
    }
};
```

**Use case:** 99% reads, 1% writes. Reads are wait-free.

## Interview Discussion Points

**Q: "How to count total covered length?"**

```cpp
int totalCovered() {
    int total = 0;
    for (auto& [start, end] : intervals) {
        total += end - start;
    }
    return total;
}
```

O(n) where n = number of intervals.

**Q: "How to support overlap queries (find all intervals overlapping [l, r])?"**

Current design doesn't support this efficiently. Need:
- **Interval Tree:** O(log n + k) where k = number of overlapping intervals
- Store intervals sorted by start, but also indexed by end

**Q: "What if intervals are [closed, closed] instead of [closed, open)?"**

Boundary conditions change:
- Overlap check: `start1 <= end2 && start2 <= end1` (vs `<`)
- Adjacent merge: `end1 + 1 == start2` becomes adjacent
- Query containment: `start <= left && end >= right`

**Q: "Comparison with segment tree?"**

| Aspect | std::map | Segment Tree |
|--------|----------|--------------|
| Add/Remove | O(n) worst | O(log n) |
| Query | O(log n) | O(log n) |
| Space | O(n intervals) | O(range size) |
| Implementation | Simple | Complex |

Segment tree is better for:
- Frequent updates
- Fixed coordinate range
- Range queries beyond just containment (sum, min, max)
