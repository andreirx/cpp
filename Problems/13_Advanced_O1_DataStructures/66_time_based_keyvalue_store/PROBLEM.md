# Time Based Key-Value Store

## Problem Statement

Design a time-based key-value data structure that can store multiple values for the same key at different timestamps and retrieve the value at a certain timestamp.

Implement the `TimeMap` class:

- `TimeMap()` - Initialize the data structure
- `void set(String key, String value, int timestamp)` - Store the key-value pair with timestamp
- `String get(String key, int timestamp)` - Return the value with the **largest timestamp <= given timestamp**. Return "" if no such value exists.

---

## Constraints

- `1 <= key.length, value.length <= 100`
- `key` and `value` consist of lowercase English letters and digits
- `1 <= timestamp <= 10^7`
- All `set` calls have **strictly increasing timestamps** (for same key)
- At most `2 * 10^5` calls to `set` and `get`

---

## Examples

### Example 1
```
Input:
["TimeMap", "set", "get", "get", "set", "get", "get"]
[[], ["foo", "bar", 1], ["foo", 1], ["foo", 3], ["foo", "bar2", 4], ["foo", 4], ["foo", 5]]

Output:
[null, null, "bar", "bar", null, "bar2", "bar2"]

Explanation:
TimeMap tm = new TimeMap();
tm.set("foo", "bar", 1);   // store ("foo", "bar", 1)
tm.get("foo", 1);          // return "bar"
tm.get("foo", 3);          // return "bar" (largest ts <= 3 is 1)
tm.set("foo", "bar2", 4);  // store ("foo", "bar2", 4)
tm.get("foo", 4);          // return "bar2"
tm.get("foo", 5);          // return "bar2" (largest ts <= 5 is 4)
```

---

## Key Insights

1. **Timestamps are strictly increasing**: Each key's history is automatically sorted
2. **Need to find largest ts <= target**: This is `upper_bound - 1` pattern
3. **Structure**: `HashMap<key, Vector<(timestamp, value)>>`
4. **O(1) set, O(log n) get**: Set just appends, get uses binary search

---

## Why Binary Search Works

```
Key "foo" history: [(1, "bar"), (4, "bar2"), (10, "bar3")]

get("foo", 6):
  upper_bound for ts=6 finds (10, "bar3")
  prev of that is (4, "bar2") ✓

get("foo", 0):
  upper_bound finds (1, "bar")
  prev would be begin() - undefined → return ""
```

---

## Important Note

The problem guarantees timestamps are strictly increasing for each key. If they weren't, we'd need to maintain sorted order ourselves (or use a map instead of vector).
