# Snapshot Array - Patterns

## Pattern Category
**Delta Storage with Binary Search**: Store only changes, reconstruct via search

---

## Recognition Triggers

| Trigger | Why This Pattern |
|---------|------------------|
| "Get value at snapshot" | Versioned storage |
| "Multiple snapshots of array" | Delta storage (not full copies) |
| "Efficient snapshot() operation" | Can't copy O(n) each time |
| "Point-in-time query" | Binary search on versions |

---

## The Architecture

```
┌────────────────────────────────────────────────────────────┐
│                    SnapshotArray                           │
├────────────────────────────────────────────────────────────┤
│  snapId: 0                                                 │
│                                                            │
│  history[0]: [(snap=-1, val=0), (snap=2, val=5)]           │
│  history[1]: [(snap=-1, val=0)]                            │
│  history[2]: [(snap=-1, val=0), (snap=1, val=7)]           │
│  history[3]: [(snap=-1, val=0), (snap=1, val=3), (snap=3, val=9)]  │
└────────────────────────────────────────────────────────────┘

Query get(3, 2):
  Search history[3] for snap_id <= 2
  Entries: (-1,0), (1,3), (3,9)
  upper_bound(2) → points to (3,9)
  prev → (1,3) → return 3
```

---

## Algorithm: Constructor

```cpp
SnapshotArray(int length) {
    history.resize(length);
    for (auto& h : history) {
        h.push_back({-1, 0});  // Initial value 0 at "snap -1"
    }
    snapId = 0;
}
```

---

## Algorithm: Set

```cpp
void set(int index, int val) {
    // If last entry is at current snapId, update it
    // Otherwise, append new entry
    if (history[index].back().first == snapId) {
        history[index].back().second = val;
    } else {
        history[index].push_back({snapId, val});
    }
}
```

Why the optimization? Multiple sets to same index before snap() should only store final value.

---

## Algorithm: Snap

```cpp
int snap() {
    return snapId++;  // Just increment counter
}
```

O(1) because we're using delta storage!

---

## Algorithm: Get

```cpp
int get(int index, int snap_id) {
    const auto& vec = history[index];

    // Find first entry with snap > snap_id
    auto it = std::upper_bound(vec.begin(), vec.end(),
        std::make_pair(snap_id, INT_MAX));

    // Move back to get entry with snap <= snap_id
    return std::prev(it)->second;
}
```

---

## Visual Example

```
Operations:
  SnapshotArray(3)      # history[i] = [(-1, 0)] for all i
  set(0, 5)             # history[0] = [(-1, 0), (0, 5)]
  set(1, 3)             # history[1] = [(-1, 0), (0, 3)]
  snap()                # snapId = 1, return 0
  set(0, 7)             # history[0] = [(-1, 0), (0, 5), (1, 7)]
  set(0, 9)             # history[0] = [(-1, 0), (0, 5), (1, 9)]  ← updated!
  snap()                # snapId = 2, return 1
  get(0, 0)             # search history[0] for snap<=0 → (0, 5) → 5
  get(0, 1)             # search history[0] for snap<=1 → (1, 9) → 9
  get(1, 1)             # search history[1] for snap<=1 → (0, 3) → 3
```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Constructor | O(n) | O(n) |
| set | O(1) | O(1) amortized |
| snap | O(1) | O(1) |
| get | O(log s) | O(1) |

Where n = length, s = number of sets at that index

---

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **History storage** | `vector<vector<pair>>` | Per-index version history |
| **Binary search** | `std::upper_bound` | O(log s) lookup |
| **Pair ordering** | Default pair comparison | Works for our needs |

---

## Interview Discussion Points

1. **Why not copy array on snap()?**
   - O(n) per snap is too slow
   - With many snaps and few changes, wastes memory

2. **Space complexity?**
   - O(n + total sets) instead of O(n * snaps)
   - Much better for sparse updates

3. **What if many sets between snaps?**
   - Optimization: only keep latest value per snapId
   - Prevents unbounded growth

4. **Thread safety?**
   - Reads are safe after snap
   - Writes need synchronization

---

## Variations

### Without Initial Entry
```cpp
// Don't pre-populate with (−1, 0)
// Handle empty history in get()
int get(int index, int snap_id) {
    if (history[index].empty()) return 0;
    // ... binary search ...
}
```

### With Map Instead of Vector
```cpp
// If snap_ids are sparse:
std::vector<std::map<int, int>> history;
// map provides upper_bound directly
```

---

## Related Problems

- Time Based Key-Value Store (similar versioning)
- Clone N-ary Tree (snapshot semantics)
- Design Version Control (full versioning system)
