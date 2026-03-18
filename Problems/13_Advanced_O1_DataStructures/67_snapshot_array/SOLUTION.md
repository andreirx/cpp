# Snapshot Array - Solution

## The Core Insight

**Delta Storage Pattern**: Don't copy entire array on each snapshot. Store only changes with their snapshot IDs. Binary search to find correct version.

## What is Delta Storage?

Delta storage is a versioning strategy where you record **only what changed** between versions,
rather than storing a full copy of the state at each version.

**Three versioning strategies compared:**

```
Strategy 1: Full Copy (Naive)
  snap 0: [5, 0, 0, 0, 0]    ← 5 values stored
  snap 1: [5, 0, 0, 0, 0]    ← 5 values stored (identical!)
  snap 2: [5, 3, 0, 0, 0]    ← 5 values stored (1 changed)
  Total: 15 values for 3 snapshots of 5 elements

Strategy 2: Delta Storage (This Problem)
  index 0: [(snap=0, val=5)]
  index 1: [(snap=2, val=3)]
  index 2: [(snap=0, val=0)]
  index 3: [(snap=0, val=0)]
  index 4: [(snap=0, val=0)]
  Total: 6 entries — only records when values change

Strategy 3: Copy-on-Write (see below)
  snap 0: pointer → [5, 0, 0, 0, 0]
  snap 1: shares snap 0's data (no copy)
  snap 2: copies only on modification
```

**Why delta storage works for this problem:**

The key property is that most indices do NOT change between snapshots. If an array has
10,000 elements but only 5 change per snapshot, full copy stores 10,000 values per snap
while delta storage stores 5.

**The reconstruction cost:** To read index `i` at snapshot `s`, you must binary search
the history for index `i` to find the last entry with `snap_id <= s`. This is O(log K)
where K = number of times index `i` was modified. The trade-off: cheaper writes (O(1)
per set, O(1) per snap) at the cost of more expensive reads (O(log K) per get).

**Where delta storage appears in practice:**
- **Git**: Packfiles store deltas between similar objects rather than full copies
- **Database WAL (Write-Ahead Log)**: Records changes, not full page copies
- **Event Sourcing**: Stores events (deltas), reconstructs state by replaying them
- **Undo systems**: Store operations (deltas) rather than full document snapshots

## Naive Approach (Too Slow)

```
snap(): Copy entire array
```
O(n) per snapshot, O(n × snapshots) space. Won't scale.

## Optimized Approach: Per-Index Version History

```cpp
vector<vector<pair<int, int>>> data;
// data[index] = [(snap_id1, value1), (snap_id2, value2), ...]
int snap_id = 0;
```

Each index maintains history only when it changes.

## Operations

### Set(index, val)
```
data[index].push_back({snap_id, val})
```

### Snap()
```
return snap_id++
```

### Get(index, snap_id)
```
Binary search in data[index] for largest snap_id <= query snap_id
Return corresponding value
```

## Complexity Analysis

**Set: O(1)** amortized

**Snap: O(1)**

**Get: O(log S)** where S = number of changes to this index

**Space: O(number of set operations)** instead of O(n × snaps)

## C++ Implementation

```cpp
class SnapshotArray {
    vector<vector<pair<int, int>>> data;  // index → [(snap_id, value), ...]
    int snap_id = 0;

public:
    SnapshotArray(int length) : data(length) {
        for (int i = 0; i < length; i++) {
            data[i].push_back({0, 0});  // Initial value 0 at snap 0
        }
    }

    void set(int index, int val) {
        if (data[index].back().first == snap_id) {
            data[index].back().second = val;  // Update current snap
        } else {
            data[index].push_back({snap_id, val});
        }
    }

    int snap() {
        return snap_id++;
    }

    int get(int index, int snap_id) {
        auto& history = data[index];

        // Binary search for largest snap_id <= query
        int left = 0, right = history.size() - 1;
        while (left < right) {
            int mid = left + (right - left + 1) / 2;
            if (history[mid].first <= snap_id) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }

        return history[left].second;
    }
};
```

## Walkthrough Example

```
SnapshotArray(3)
data = [[(0,0)], [(0,0)], [(0,0)]]

set(0, 5)
data = [[(0,5)], [(0,0)], [(0,0)]]

snap() returns 0, snap_id becomes 1

set(0, 6)
data = [[(0,5), (1,6)], [(0,0)], [(0,0)]]

get(0, 0) → search in [(0,5), (1,6)] for ≤0 → (0,5) → return 5
get(0, 1) → search for ≤1 → (1,6) → return 6
```

## Key Insight: Sparse Storage

Most indices don't change between snapshots. By storing only changes:
- Space efficient for sparse updates
- Each index tracked independently
- No wasted storage for unchanged indices

## Alternative: Copy-on-Write

Copy-on-Write (COW) is a different versioning strategy. The idea: multiple snapshots
**share** the same underlying data until one of them needs to modify it. Only at the
point of modification does the system make a private copy.

**How it works step by step:**

```
1. snap() → mark current data as "shared" (reference count > 1)
2. set(i, val):
   - If data is shared (refcount > 1):
     a. Create private copy of the data
     b. Decrement original's refcount
     c. Modify the private copy
   - If data is private (refcount == 1):
     a. Modify directly (no copy needed)
3. get(i, snap_id) → follow pointer to that snapshot's data, read directly O(1)
```

**Trade-off vs delta storage:**

| Aspect | Delta Storage | Copy-on-Write |
|--------|--------------|---------------|
| snap() | O(1) | O(1) |
| set() | O(1) | O(1) if private, O(n) if shared (copies array) |
| get() | O(log K) binary search | O(1) direct read |
| Space (sparse updates) | O(changes) — excellent | O(n) per modified snapshot — poor |
| Space (dense updates) | O(changes) = O(n × snaps) | O(n) per snapshot — same |

Delta storage wins when updates are sparse (few indices change per snapshot).
COW wins when reads dominate and updates are rare after snapshot creation.

**Where COW appears in practice:**
- **Linux fork()**: Child process shares parent's memory pages; pages are copied
  only when either process writes to them (via page fault handler + MMU)
- **std::string in older C++ (pre-C++11)**: Some implementations shared string
  buffers between copies, copying on modification
- **ZFS/Btrfs filesystems**: File system snapshots share data blocks; modified
  blocks get new copies while snapshots retain the originals
- **Persistent data structures**: Functional programming languages use structural
  sharing (a form of COW) for immutable collections

---

# TECH LEAD ESCALATION

## The Interview Trap: Binary Search Edge Cases

**Problem: Find the largest snap_id <= query**

This is NOT a direct match. Must find "floor" value.

### Wrong: lower_bound
```cpp
auto it = lower_bound(vec.begin(), vec.end(), target);
// Returns first element >= target
// If target is 5 and vec = [3, 7, 10]:
//   lower_bound returns iterator to 7
//   But we want 3 (the largest <= 5)
```

### Correct: upper_bound then decrement
```cpp
// upper_bound returns first element > target
// Then we decrement to get largest <= target
auto it = upper_bound(vec.begin(), vec.end(), target);
--it;  // Now points to largest <= target
```

**But there's a subtle bug with pairs:**

```cpp
vector<pair<int,int>> history = {{0, 5}, {2, 10}, {4, 7}};
int snap_id = 2;

// WRONG: This finds first pair > (2, ?)
auto it = upper_bound(history.begin(), history.end(), {snap_id, ???});
// What value for second element?
```

**Pair comparison is lexicographic:**
- (2, 10) < (2, 11)
- (2, 10) < (3, 0)

**Solution: Use INT_MAX as second element**
```cpp
auto it = upper_bound(history.begin(), history.end(),
                      make_pair(snap_id, INT_MAX));
// (2, INT_MAX) is greater than (2, any_real_value)
// So upper_bound finds first pair with snap > 2
--it;  // Now at snap = 2 or largest snap < 2
```

**Alternative: Custom comparator (cleaner)**
```cpp
auto it = upper_bound(history.begin(), history.end(), snap_id,
    [](int snap, const pair<int,int>& p) {
        return snap < p.first;  // Only compare snap_ids
    });
--it;
```

### The Sentinel Pattern

The initial `(-1, 0)` entry is critical:
```cpp
history[i] = {(-1, 0)};
```

Without it:
- Query snap_id=0 with history=[(5, 100), (7, 200)]
- upper_bound finds position 0 (first > 0)
- Decrement goes... where? UB or wrong result

With sentinel:
- history=[(-1, 0), (5, 100), (7, 200)]
- upper_bound for snap=0 finds (5, 100)
- Decrement gives (-1, 0), correctly returning initial value 0

## Memory Layout: Vector of Vectors Problem

```cpp
vector<vector<pair<int, int>>> history;
```

**Memory layout in reality:**
```
history[0] → heap pointer → [pair, pair, pair, ...]
history[1] → heap pointer → [pair, pair, ...]
history[2] → heap pointer → [pair, ...]
...

Each inner vector:
- 24 bytes overhead (pointer, size, capacity)
- Separate heap allocation
- Non-contiguous with other indices
```

**Cache behavior:** Iterating over history[0], then history[1], likely cache misses.

**Production optimization: Flat storage with indices**

```cpp
class SnapshotArrayFlat {
    vector<pair<int, int>> allPairs;  // Contiguous storage
    vector<pair<int, int>> indexToRange;  // [start, end) into allPairs

    // ...
};
```

But this makes dynamic append expensive (shifts all following data).

**Better: Per-index small buffer optimization**

```cpp
struct IndexHistory {
    static const int INLINE_CAPACITY = 4;
    union {
        pair<int,int> inline_data[INLINE_CAPACITY];  // No heap allocation
        struct {
            pair<int,int>* heap_data;
            size_t heap_capacity;
        };
    };
    size_t size;
    bool using_heap;

    // Most indices have few changes → inline storage suffices
    // Heavy indices spill to heap
};
```

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentSnapshotArray {
    std::mutex mtx;
    SnapshotArray arr;

    void set(int index, int val) {
        std::lock_guard<std::mutex> lock(mtx);
        arr.set(index, val);
    }
    // ...
};
```

### Level 2: Reader-Writer Lock - PARTIALLY HELPS

```cpp
class ConcurrentSnapshotArray {
    std::shared_mutex mtx;

    int snap() {
        std::unique_lock<std::shared_mutex> lock(mtx);
        return arr.snap();  // Must be exclusive (modifies snap_id)
    }

    void set(int index, int val) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        arr.set(index, val);  // Must be exclusive (modifies history)
    }

    int get(int index, int snap_id) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return arr.get(index, snap_id);  // Read-only, can share
    }
};
```

**Benefit:** get() is truly read-only. If workload is read-heavy, big win.

### Level 3: Per-Index Locks (Fine-Grained)

```cpp
class FineGrainedSnapshotArray {
    std::atomic<int> snapId{0};
    vector<std::mutex> indexMutexes;
    vector<vector<pair<int,int>>> history;

    int snap() {
        return snapId.fetch_add(1, std::memory_order_seq_cst);
    }

    void set(int index, int val) {
        std::lock_guard<std::mutex> lock(indexMutexes[index]);
        // Only locks this index
        // Other indices can be modified concurrently
        int currentSnap = snapId.load(std::memory_order_acquire);
        // ... append to history[index]
    }

    int get(int index, int snap_id) {
        std::lock_guard<std::mutex> lock(indexMutexes[index]);
        // Only locks this index
        return binarySearch(history[index], snap_id);
    }
};
```

**Tradeoff:**
- Pros: set(0, x) and set(1, y) can happen concurrently
- Cons: More mutex overhead (one per index), potential for priority inversion

### Level 4: Lock-Free (MVCC-style)

For truly high concurrency, use Multi-Version Concurrency Control:
- Each set() creates immutable version
- Readers see consistent snapshot without locking
- Writers use CAS for conflict resolution

This is how databases (PostgreSQL, MySQL InnoDB) implement snapshots.

## Interview Discussion Points

**Q: "Space complexity for N elements, S snapshots, K changes?"**

- Naive (copy entire array): O(N × S)
- Delta storage: O(K) where K = total set operations
- Best case: K << N × S (sparse updates)
- Worst case: K = N × S (dense updates, same as naive)

**Q: "What if we need to delete a snapshot?"**

Cannot easily delete middle snapshots with delta storage.
Options:
1. Mark snapshot as "deleted", skip in queries (space leak)
2. Compact: merge deleted snap ranges (expensive, O(total entries))
3. Use interval tree for range validity

**Q: "How to support snap() that returns the array state?"**

Current design: snap() returns ID, get() reconstructs individual values.

To return full array: O(N × log(average changes per index))
```cpp
vector<int> getSnapshotState(int snap_id) {
    vector<int> result(history.size());
    for (int i = 0; i < history.size(); i++) {
        result[i] = get(i, snap_id);
    }
    return result;
}
```

**Q: "What about branch-and-merge (like git)?"**

Delta storage supports linear history only. For branching:
- Use persistent data structures (immutable updates)
- Or explicit DAG of changes with merge semantics

**Q: "Comparison to persistent data structures?"**

| Aspect | Delta Storage | Persistent DS |
|--------|--------------|---------------|
| snap() | O(1) | O(1) |
| set() | O(1) | O(log n) path copy |
| get() | O(log S) binary search | O(log n) tree traversal |
| Branching | Not supported | Natural |
| Space | O(changes) | O(changes × log n) |

Persistent DS (like persistent segment tree) is more general but has higher overhead.
