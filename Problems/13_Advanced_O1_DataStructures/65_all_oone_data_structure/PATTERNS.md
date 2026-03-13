# All O'one Data Structure - Patterns

## Pattern Category
**Bucket List**: Doubly-linked list of count buckets for O(1) min/max access

---

## Recognition Triggers

| Trigger | Why This Pattern |
|---------|------------------|
| "O(1) increment, decrement, max, min" | Need ordered buckets |
| "Track counts with O(1) extremes" | Bucket list pattern |
| "Frequency tracking with fast min/max" | Not heap (O(log n)) |

---

## The Architecture

```
┌────────────────────────────────────────────────────────────┐
│                    All O'one Structure                     │
├────────────────────────────────────────────────────────────┤
│  Bucket List:                                              │
│    [cnt=1:{a,b}] ↔ [cnt=3:{c}] ↔ [cnt=7:{d,e,f}]           │
│         ↑                              ↑                   │
│     front(min)                    back(max)                │
│                                                            │
│  keyToBucket: {a→it1, b→it1, c→it2, d→it3, e→it3, f→it3}  │
└────────────────────────────────────────────────────────────┘
```

---

## The Bucket Structure

```cpp
struct Bucket {
    int count;
    std::unordered_set<std::string> keys;
};

std::list<Bucket> buckets;  // Sorted by count
std::unordered_map<std::string, std::list<Bucket>::iterator> keyToBucket;
```

---

## Algorithm: Increment

```cpp
void inc(string key) {
    if (!keyToBucket.count(key)) {
        // New key: insert into count=1 bucket
        if (buckets.empty() || buckets.front().count != 1) {
            buckets.push_front({1, {}});
        }
        buckets.front().keys.insert(key);
        keyToBucket[key] = buckets.begin();
    } else {
        // Existing key: move to next bucket
        auto curr = keyToBucket[key];
        auto next = std::next(curr);

        // Create next bucket if needed
        if (next == buckets.end() || next->count != curr->count + 1) {
            next = buckets.insert(next, {curr->count + 1, {}});
        }

        // Move key
        next->keys.insert(key);
        keyToBucket[key] = next;

        // Remove from old bucket
        curr->keys.erase(key);
        if (curr->keys.empty()) buckets.erase(curr);
    }
}
```

---

## Algorithm: Decrement

```cpp
void dec(string key) {
    if (!keyToBucket.count(key)) return;

    auto curr = keyToBucket[key];

    if (curr->count == 1) {
        // Remove key entirely
        keyToBucket.erase(key);
    } else {
        // Move to previous bucket
        auto prev = buckets.end();
        if (curr != buckets.begin()) prev = std::prev(curr);

        if (curr == buckets.begin() || prev->count != curr->count - 1) {
            prev = buckets.insert(curr, {curr->count - 1, {}});
        }

        prev->keys.insert(key);
        keyToBucket[key] = prev;
    }

    // Remove from old bucket
    curr->keys.erase(key);
    if (curr->keys.empty()) buckets.erase(curr);
}
```

---

## Algorithm: GetMax/GetMin

```cpp
string getMaxKey() {
    return buckets.empty() ? "" : *buckets.back().keys.begin();
}

string getMinKey() {
    return buckets.empty() ? "" : *buckets.front().keys.begin();
}
```

---

## Key Insight: Adjacent Bucket Property

When incrementing a key at count `c`:
- The next bucket is EITHER `c+1` OR doesn't exist between current and next
- We only need to check/create the adjacent bucket
- This makes the operation O(1)

```
Increment key in bucket[3]:
  Before: [1] ↔ [3] ↔ [7]
                 ↑
  Option 1: bucket[4] doesn't exist
            Create: [1] ↔ [3] ↔ [4] ↔ [7]

  Option 2: bucket[4] already exists
            Just move key to it
```

---

## C++11 Notes

```cpp
// std::list::insert inserts BEFORE iterator
auto next = std::next(curr);
if (next == buckets.end() || next->count != curr->count + 1) {
    next = buckets.insert(next, {curr->count + 1, {}});
}
// After insert, 'next' points to newly inserted bucket

// std::unordered_set for O(1) key operations within bucket
std::unordered_set<std::string> keys;
keys.insert(key);  // O(1)
keys.erase(key);   // O(1)
*keys.begin();     // Any element (for getMax/getMin)
```

---

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Bucket list** | `std::list<Bucket>` | O(1) insert/erase, stable iterators |
| **Keys in bucket** | `std::unordered_set<string>` | O(1) add/remove |
| **Key to bucket** | `std::unordered_map<string, iterator>` | O(1) lookup |

---

## Edge Cases

1. **Inc new key when list empty**: Create bucket[1]
2. **Dec key with count 1**: Remove from structure entirely
3. **Empty structure**: getMax/getMin return ""
4. **Single key, multiple operations**: Bucket moves correctly

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| inc | O(1) | - |
| dec | O(1) | - |
| getMaxKey | O(1) | - |
| getMinKey | O(1) | - |
| Overall space | - | O(n) |

---

## Related Problems

- LFU Cache (similar frequency bucketing)
- Top K Frequent Elements (frequency tracking)
- Design Leaderboard (ranking with updates)
