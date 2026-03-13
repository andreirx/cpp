# All O'one Data Structure

## Problem Statement

Design a data structure to store string counts with the following operations, all in **O(1)** time:

- `inc(key)` - Increment the count of `key` by 1. If key doesn't exist, insert with count 1.
- `dec(key)` - Decrement the count of `key` by 1. If count becomes 0, remove the key.
- `getMaxKey()` - Return any key with the maximum count. Return "" if empty.
- `getMinKey()` - Return any key with the minimum count. Return "" if empty.

---

## Constraints

- `1 <= key.length <= 10`
- `key` consists of lowercase English letters
- At most `5 * 10^4` calls to `inc`, `dec`, `getMaxKey`, and `getMinKey`

---

## Examples

### Example 1
```
Input:
["AllOne", "inc", "inc", "getMaxKey", "getMinKey", "inc", "getMaxKey", "getMinKey"]
[[], ["hello"], ["hello"], [], [], ["leet"], [], []]

Output:
[null, null, null, "hello", "hello", null, "hello", "leet"]

Explanation:
AllOne allOne = new AllOne();
allOne.inc("hello");     // count["hello"] = 1
allOne.inc("hello");     // count["hello"] = 2
allOne.getMaxKey();      // return "hello" (count = 2)
allOne.getMinKey();      // return "hello" (only key)
allOne.inc("leet");      // count["leet"] = 1
allOne.getMaxKey();      // return "hello" (count = 2)
allOne.getMinKey();      // return "leet" (count = 1)
```

---

## Key Insights

1. **The Challenge**: Finding max/min typically requires O(n) scan or O(log n) heap
2. **The Solution**: **Bucket List** - Doubly linked list of count buckets
3. **Structure**:
   - Each bucket holds a count value and set of keys with that count
   - Buckets are ordered by count (ascending)
   - `front()` = minimum, `back()` = maximum
   - HashMap maps each key to its bucket iterator

---

## Architecture

```
Bucket List (sorted by count):
[count=1: {leet}] ↔ [count=2: {hello}] ↔ [count=5: {world}]
     ↑                    ↑                    ↑
   minKey              (middle)             maxKey

HashMap:
  "leet"  → iterator to bucket[1]
  "hello" → iterator to bucket[2]
  "world" → iterator to bucket[5]
```

---

## Why This Is Hard

- Simple HashMap gives O(1) inc/dec but O(n) getMax/getMin
- Heap gives O(log n) operations but complicates updates
- Need O(1) for ALL operations simultaneously
- Must efficiently move keys between count buckets
