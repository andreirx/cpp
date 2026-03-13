# Time-Based Key-Value Store - Solution

## The Core Insight

Store multiple versions of each key with timestamps. Use binary search on timestamps to find the appropriate version.

## Data Structure Design

```cpp
unordered_map<string, vector<pair<int, string>>> store;
// key → [(timestamp1, value1), (timestamp2, value2), ...]
// Timestamps are guaranteed to be strictly increasing per key
```

## Operations

### Set(key, value, timestamp)
```
store[key].push_back({timestamp, value})
```

### Get(key, timestamp)
```
If key not in store: return ""
Find largest timestamp <= query timestamp using binary search
If found: return corresponding value
Else: return ""
```

## Why Binary Search Works

Timestamps are inserted in increasing order (guaranteed by problem). Vector is sorted by timestamp, enabling O(log n) search.

## Complexity Analysis

**Set: O(1)** amortized (vector push_back)

**Get: O(log n)** where n = number of versions for this key

**Space: O(total set operations)**

## C++ Implementation

```cpp
class TimeMap {
    unordered_map<string, vector<pair<int, string>>> store;

public:
    void set(string key, string value, int timestamp) {
        store[key].push_back({timestamp, value});
    }

    string get(string key, int timestamp) {
        if (!store.count(key)) return "";

        auto& vec = store[key];

        // Binary search for largest timestamp <= query
        int left = 0, right = vec.size() - 1;
        int result = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (vec[mid].first <= timestamp) {
                result = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return result >= 0 ? vec[result].second : "";
    }
};
```

## Using STL upper_bound

```cpp
string get(string key, int timestamp) {
    if (!store.count(key)) return "";

    auto& vec = store[key];
    auto it = upper_bound(vec.begin(), vec.end(), make_pair(timestamp, string(127, 'z')));

    if (it == vec.begin()) return "";
    return prev(it)->second;
}
```

`upper_bound` finds first element > timestamp. Previous element is largest <= timestamp.

## Walkthrough Example

```
set("foo", "bar", 1)
store["foo"] = [(1, "bar")]

get("foo", 1) → binary search finds (1, "bar") → "bar"
get("foo", 3) → binary search finds (1, "bar") ≤ 3 → "bar"

set("foo", "bar2", 4)
store["foo"] = [(1, "bar"), (4, "bar2")]

get("foo", 4) → finds (4, "bar2") → "bar2"
get("foo", 5) → finds (4, "bar2") ≤ 5 → "bar2"
```

## Edge Cases

1. **Key doesn't exist**: Return ""
2. **Timestamp before first version**: Return ""
3. **Exact timestamp match**: Return that version
4. **Timestamp between versions**: Return earlier version

## Alternative: Using std::map

```cpp
unordered_map<string, map<int, string>> store;
// map<int, string> is sorted by timestamp

string get(string key, int timestamp) {
    if (!store.count(key)) return "";
    auto& m = store[key];
    auto it = m.upper_bound(timestamp);
    if (it == m.begin()) return "";
    return prev(it)->second;
}
```

Same complexity, slightly cleaner code, but more memory overhead.

---

# TECH LEAD ESCALATION

## The Interview Trap: upper_bound with Pairs

**The subtle bug in STL approach:**

```cpp
auto it = upper_bound(vec.begin(), vec.end(), make_pair(timestamp, string(127, 'z')));
```

This relies on lexicographic pair comparison:
- (4, "bar") < (4, "baz") because "bar" < "baz"
- To find first timestamp > query, we need a value that's "greater than any string"

**Why `string(127, 'z')` is fragile:**
- Works for ASCII alphanumeric strings
- Fails for unicode, binary data, or strings starting with `{`, `|`, `}` (ASCII 123-125)

**Robust approach: Custom comparator**

```cpp
string get(string key, int timestamp) {
    auto& vec = store[key];

    // Compare only timestamps, ignore values
    auto it = upper_bound(vec.begin(), vec.end(), timestamp,
        [](int ts, const pair<int, string>& p) {
            return ts < p.first;  // Looking for first pair where ts < pair.timestamp
        });

    if (it == vec.begin()) return "";
    return prev(it)->second;
}
```

**Note the asymmetry:** In `upper_bound` with custom comparator, the signature is `comp(value, element)` where `value` is what we're searching for and `element` is from the container.

## Memory Layout: String Storage Overhead

```cpp
unordered_map<string, vector<pair<int, string>>> store;
```

Each entry:
- `pair<int, string>`: 4 bytes (int) + 32 bytes (typical string) + padding = ~40 bytes
- If same value stored repeatedly: massive duplication

**Production optimization: String interning**

```cpp
class TimeMapInterned {
    unordered_set<string> stringPool;  // Deduplicates strings
    unordered_map<string, vector<pair<int, const string*>>> store;

    void set(string key, string value, int timestamp) {
        // Insert returns iterator to existing or newly inserted string
        auto it = stringPool.insert(value).first;
        store[key].push_back({timestamp, &(*it)});  // Store pointer, not copy
    }
};
```

**Trade-off:** Pointer indirection vs memory savings. Worth it when:
- Same values appear repeatedly (e.g., "active", "inactive" status)
- Values are large strings

## Thread Safety Escalation

Time-based systems have unique concurrency challenges.

### Level 1: Single Mutex
```cpp
class ConcurrentTimeMap {
    std::mutex mtx;
    TimeMap tm;

    void set(string key, string value, int timestamp) {
        std::lock_guard<std::mutex> lock(mtx);
        tm.set(key, value, timestamp);
    }
};
```

### Level 2: Reader-Writer Lock

```cpp
class ConcurrentTimeMap {
    std::shared_mutex mtx;

    void set(string key, string value, int timestamp) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        tm.set(key, value, timestamp);
    }

    string get(string key, int timestamp) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return tm.get(key, timestamp);  // Read-only, can share
    }
};
```

**get() is truly read-only** - unlike LRU/LFU, reading doesn't modify any state. Multiple readers can proceed concurrently.

### Level 3: Per-Key Locks

```cpp
class PerKeyTimeMap {
    std::shared_mutex globalMtx;  // Protects store map itself
    struct KeyData {
        std::shared_mutex mtx;
        vector<pair<int, string>> versions;
    };
    unordered_map<string, unique_ptr<KeyData>> store;

    string get(string key, int timestamp) {
        KeyData* kd;
        {
            std::shared_lock<std::shared_mutex> glock(globalMtx);
            auto it = store.find(key);
            if (it == store.end()) return "";
            kd = it->second.get();
        }
        std::shared_lock<std::shared_mutex> klock(kd->mtx);
        return binarySearch(kd->versions, timestamp);
    }
};
```

**Benefit:** Operations on different keys don't block each other.

## Production Feature: TTL (Time-To-Live)

Real time-based stores often expire old data:

```cpp
class TimeMapWithTTL {
    int ttl;  // Entries older than this are expired

    string get(string key, int currentTime) {
        // Standard binary search
        auto& vec = store[key];
        auto it = upper_bound(...);
        if (it == vec.begin()) return "";
        --it;

        // TTL check: Is this entry too old?
        if (currentTime - it->first > ttl) {
            return "";  // Expired
        }
        return it->second;
    }

    void cleanup(int currentTime) {
        for (auto& [key, vec] : store) {
            // Remove entries older than currentTime - ttl
            auto expireBefore = currentTime - ttl;
            auto it = lower_bound(vec.begin(), vec.end(), make_pair(expireBefore, string()),
                [](const auto& a, const auto& b) { return a.first < b.first; });
            vec.erase(vec.begin(), it);  // O(n) but infrequent
        }
    }
};
```

## Interview Discussion Points

**Q: "What if timestamps aren't monotonically increasing?"**

The problem guarantees increasing timestamps. If not:
- Option 1: Sort on insertion (O(n) per set)
- Option 2: Use `std::map<int, string>` instead of vector (O(log n) per set)
- Option 3: Batch unsorted inserts, sort periodically

**Q: "How to delete a specific version?"**

Current design doesn't support deletion. To add:
```cpp
void remove(string key, int timestamp) {
    auto& vec = store[key];
    auto it = lower_bound(vec.begin(), vec.end(), make_pair(timestamp, string()),
        [](const auto& a, const auto& b) { return a.first < b.first; });
    if (it != vec.end() && it->first == timestamp) {
        vec.erase(it);  // O(n) shift
    }
}
```

For O(log n) deletion, use `std::map` instead of vector.

**Q: "Space optimization for many versions?"**

If a key has millions of versions:
1. **Compression:** Store deltas between consecutive values
2. **Tiering:** Recent versions in memory, old versions on disk
3. **Sampling:** Keep every Nth old version (lossy)

**Q: "Comparison with snapshot array (problem 67)?"**

| Aspect | TimeMap | SnapshotArray |
|--------|---------|---------------|
| Keys | String (arbitrary) | Integer indices 0..n-1 |
| Timestamps | Arbitrary (user-provided) | Sequential snap IDs |
| Per-key data | Vector of (ts, value) | Vector of (snap_id, value) |
| set() caller | Provides timestamp | Uses current snap_id |
| snap() equivalent | None (implicit) | Explicit snap() call |

Both use the same binary search pattern for versioned lookup.
