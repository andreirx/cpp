# LFU Cache

## Problem Statement

Design and implement a data structure for a **Least Frequently Used (LFU)** cache.

Implement the `LFUCache` class:
- `LFUCache(int capacity)` - Initialize with positive capacity
- `int get(int key)` - Return value if key exists, else -1. Increments use count.
- `void put(int key, int value)` - Update or insert. If at capacity, evict **least frequently used** key before inserting. If tie, evict **least recently used** among them.

**All operations must be O(1) time complexity.**

---

## What Keys and Values Represent

In this problem, **key** and **value** are abstract integer identifiers. In real systems:

| Domain | Key (identifier) | Value (cached data) |
|--------|------------------|---------------------|
| **CDN Cache** | Content hash | Media file chunk |
| **API Response Cache** | Endpoint + params hash | JSON response |
| **Feature Flag Cache** | Flag name hash | Boolean/config value |
| **ML Model Cache** | Model version ID | Serialized weights |
| **Recommendation Cache** | User ID | Precomputed recommendations |

**For this problem:**
- `key` = unique identifier for a cacheable resource
- `value` = the data associated with that resource

**Why LFU over LRU?**
LFU protects "hot" items that are accessed frequently. A resource accessed 1000 times won't be evicted just because it wasn't accessed in the last second. This matters for:
- **Popular content:** Viral videos shouldn't be evicted during a brief lull
- **Core API responses:** Frequently-used endpoints stay cached
- **Heavy computations:** Expensive-to-recompute results are protected

The integers are simplifications. The problem focuses on the **two-level eviction policy** (frequency first, then recency) and **O(1) guarantees**.

---

## Constraints

- `0 <= capacity <= 10^4`
- `0 <= key <= 10^5`
- `0 <= value <= 10^9`
- At most `2 * 10^5` calls to `get` and `put`

---

## Examples

### Example 1
```
Input:
["LFUCache", "put", "put", "get", "put", "get", "get", "put", "get", "get", "get"]
[[2], [1, 1], [2, 2], [1], [3, 3], [2], [3], [4, 4], [1], [3], [4]]

Output:
[null, null, null, 1, null, -1, 3, null, -1, 3, 4]

Explanation:
LFUCache lfu = new LFUCache(2);
lfu.put(1, 1);   // cache=[1,_], cnt(1)=1
lfu.put(2, 2);   // cache=[2,1], cnt(2)=1, cnt(1)=1
lfu.get(1);      // return 1, cache=[1,2], cnt(1)=2
lfu.put(3, 3);   // evict key 2 (LFU, cnt=1), cache=[3,1], cnt(3)=1, cnt(1)=2
lfu.get(2);      // return -1 (evicted)
lfu.get(3);      // return 3, cnt(3)=2
lfu.put(4, 4);   // evict key 1 or 3? Both cnt=2, but 1 is LRU among them
                 // Actually key 3 was accessed more recently, evict key 1
                 // cache=[4,3], cnt(4)=1, cnt(3)=2
lfu.get(1);      // return -1 (evicted)
lfu.get(3);      // return 3, cnt(3)=3
lfu.get(4);      // return 4, cnt(4)=2
```

---

## Key Insights

1. **Two-level ordering**: First by frequency, then by recency within frequency
2. **Track minimum frequency**: For O(1) eviction, know which frequency bucket to evict from
3. **Frequency bucket structure**: Each frequency maps to a list of keys (ordered by recency)
4. **Three hash maps**:
   - `key → (value, frequency)`
   - `frequency → list<keys>`
   - `key → iterator in frequency list`

---

## Why This Is Hard

- LRU Cache is one level of ordering (just recency)
- LFU requires TWO levels (frequency, then recency)
- Must track `minFreq` and update it correctly when frequencies change
- Moving between frequency lists must be O(1)
