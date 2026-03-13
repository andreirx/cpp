# Snapshot Array

## Problem Statement

Implement a `SnapshotArray` that supports the following interface:

- `SnapshotArray(int length)` - Initialize with given length. Initially all elements are 0.
- `void set(int index, int val)` - Set element at index to val.
- `int snap()` - Take a snapshot and return the snap_id (starting from 0).
- `int get(int index, int snap_id)` - Return the value at index at the time of the snapshot.

---

## Constraints

- `1 <= length <= 5 * 10^4`
- `0 <= index < length`
- `0 <= val <= 10^9`
- `0 <= snap_id <` (number of snap() calls)
- At most `5 * 10^4` calls to `set`, `snap`, and `get`

---

## Examples

### Example 1
```
Input:
["SnapshotArray","set","snap","set","get"]
[[3],[0,5],[],[0,6],[0,0]]

Output:
[null,null,0,null,5]

Explanation:
SnapshotArray arr = new SnapshotArray(3);  // [0,0,0]
arr.set(0, 5);  // [5,0,0]
arr.snap();     // Take snapshot, return snap_id = 0
arr.set(0, 6);  // [6,0,0]
arr.get(0, 0);  // Return 5 (value at index 0 when snap_id was 0)
```

---

## Key Insights

1. **Naive approach fails**: Copying entire array on each `snap()` is O(n) per snapshot
2. **Delta storage**: Only store changes, not full copies
3. **Structure**: `vector<vector<pair<snap_id, value>>>`
   - Each index has its own history of changes
4. **Query**: Binary search within index's history for snap_id

---

## Why Delta Storage Works

```
Operations:
  set(0, 5) at snap -1 (before any snap)
  snap() → snap_id 0
  set(0, 6) at snap 0
  snap() → snap_id 1
  set(1, 10) at snap 1

Storage:
  index 0: [(-1, 0), (0, 6)]     ← changed after snap 0
  index 1: [(-1, 0), (1, 10)]   ← changed after snap 1
  index 2: [(-1, 0)]            ← never changed

get(0, 0):
  Binary search in index 0's history for snap_id <= 0
  (-1, 0) and (0, 6)... wait, we need value AT snap 0
  Actually, set(0,5) happened before snap(), then set(0,6) after
  We store snap_id when the SET was called, not when it applies
```

---

## Important Subtlety

The snap_id stored with each value represents **the current snap_id when `set()` was called**. When querying, we find the latest entry with snap_id <= query_snap_id.

```
Initial: snapId = 0
set(0, 5)  → store (0, 5)    # current snapId is 0
snap()     → snapId becomes 1, return 0
set(0, 6)  → store (1, 6)    # current snapId is 1

get(0, 0): find entry with snap_id <= 0 → (0, 5) → return 5
get(0, 1): find entry with snap_id <= 1 → (1, 6) → return 6
```
