# Time Based Key-Value Store - Patterns

## Pattern Category
**Versioned Storage with Binary Search**: Store history, query by version

---

## Recognition Triggers

| Trigger | Why This Pattern |
|---------|------------------|
| "Multiple values at different times" | Versioned storage |
| "Get value at or before timestamp" | Binary search on sorted times |
| "Time-series data" | Append-only with lookup |
| "Snapshot-like queries" | Point-in-time retrieval |

---

## The Architecture

```
┌─────────────────────────────────────────────────────────┐
│                      TimeMap                            │
├─────────────────────────────────────────────────────────┤
│  store: HashMap<key, Vector<(timestamp, value)>>        │
│                                                         │
│  "foo" → [(1, "bar"), (4, "bar2"), (10, "bar3")]        │
│  "baz" → [(2, "qux"), (5, "quux")]                      │
└─────────────────────────────────────────────────────────┘

get("foo", 6):
  Binary search in foo's vector for timestamp <= 6
  upper_bound(6) → points to (10, "bar3")
  prev → (4, "bar2") ✓
```

---

## Algorithm: Set

```cpp
void set(string key, string value, int timestamp) {
    store[key].push_back({timestamp, value});
    // O(1) - just append (timestamps are strictly increasing)
}
```

---

## Algorithm: Get

```cpp
string get(string key, int timestamp) {
    if (!store.count(key)) return "";

    const auto& vec = store[key];

    // Find first element with timestamp > target
    auto it = std::upper_bound(vec.begin(), vec.end(),
        std::make_pair(timestamp, std::string(1, '\x7f')));

    if (it == vec.begin()) return "";  // All timestamps > target

    --it;  // Move to last element <= target
    return it->second;
}
```

---

## The upper_bound Trick

```cpp
// We want: largest timestamp <= target
// upper_bound finds: first element > target
// So: (upper_bound - 1) gives us what we want

// But upper_bound on pairs compares both elements
// We need a "dummy" pair that's > any valid pair at same timestamp

std::make_pair(timestamp, std::string(1, '\x7f'))
// '\x7f' (127) is > any printable char, so this pair is > any at same ts
```

---

## C++11 Implementation

```cpp
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>

class TimeMap {
    std::unordered_map<std::string,
        std::vector<std::pair<int, std::string>>> store;

public:
    TimeMap() {}

    void set(std::string key, std::string value, int timestamp) {
        store[key].emplace_back(timestamp, value);
    }

    std::string get(std::string key, int timestamp) {
        if (!store.count(key)) return "";

        const auto& vec = store[key];

        // Create a pair that's > any pair with same timestamp
        auto it = std::upper_bound(vec.begin(), vec.end(),
            std::make_pair(timestamp, std::string(1, '\x7f')));

        if (it == vec.begin()) return "";

        return std::prev(it)->second;
    }
};
```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| set | O(1) | O(1) per call |
| get | O(log n) | O(1) |
| Total space | - | O(total set calls) |

---

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Key→History** | `unordered_map<string, vector>` | O(1) key lookup |
| **History storage** | `vector<pair<int, string>>` | Sorted, binary searchable |
| **Binary search** | `std::upper_bound` | O(log n) lookup |

---

## Interview Discussion Points

1. **Why not map<timestamp, value>?**
   - Would work, but vector is more memory efficient
   - Binary search on vector is cache-friendly

2. **What if timestamps aren't increasing?**
   - Would need `std::map` or manual sorting
   - Or insert in sorted position (O(n) per insert)

3. **What about deletes?**
   - Could mark as deleted instead of removing
   - Or use tombstones

4. **Thread safety?**
   - Reads are safe (const operations)
   - Writes need synchronization

---

## Variations

### With Updates at Same Timestamp
```cpp
// If same timestamp can have updates:
void set(string key, string value, int timestamp) {
    auto& vec = store[key];
    if (!vec.empty() && vec.back().first == timestamp) {
        vec.back().second = value;  // Update
    } else {
        vec.emplace_back(timestamp, value);  // Append
    }
}
```

### With Deletion
```cpp
// Use special sentinel value for deleted
void del(string key, int timestamp) {
    store[key].emplace_back(timestamp, TOMBSTONE);
}

string get(string key, int timestamp) {
    // ... binary search ...
    if (result == TOMBSTONE) return "";
    return result;
}
```

---

## Related Problems

- Snapshot Array (similar versioning concept)
- Design Hit Counter (time-based counting)
- Logger Rate Limiter (time-based decisions)
