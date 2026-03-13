# LRU Cache

## Problem Statement

Design a data structure that follows the constraints of a Least Recently Used (LRU) cache.

Implement the `LRUCache` class:
- `LRUCache(int capacity)` Initialize the cache with positive size capacity.
- `int get(int key)` Return the value of the key if it exists, otherwise return -1.
- `void put(int key, int value)` Update the value if key exists. Otherwise, add the key-value pair. If the number of keys exceeds capacity, evict the least recently used key.

**Both `get` and `put` must run in O(1) average time complexity.**

---

## What Keys and Values Represent

In this problem, **key** and **value** are abstract integer identifiers. In real systems:

| Domain | Key (identifier) | Value (cached data) |
|--------|------------------|---------------------|
| **Web Page Cache** | URL hash or page ID | Rendered HTML content |
| **Database Query Cache** | Query fingerprint | Query result set |
| **Texture Cache (GPU)** | Texture asset ID | Pixel data pointer |
| **DNS Cache** | Domain name hash | IP address |
| **Session Cache** | Session token | User state object |

**For this problem:**
- `key` = unique identifier for a cacheable resource (think: "page ID" or "asset ID")
- `value` = the data associated with that resource (think: "page content" or "computed result")

The integers are simplifications. The data structure mechanics work identically regardless of actual types. The problem focuses on the **eviction policy** (least recently used) and **O(1) guarantees**, not the semantic meaning of cached data.

---

## Examples

**Example 1:**
```
LRUCache cache(2);
cache.put(1, 1);    // cache: {1=1}
cache.put(2, 2);    // cache: {1=1, 2=2}
cache.get(1);       // returns 1, cache: {2=2, 1=1} (1 is now most recent)
cache.put(3, 3);    // evicts key 2, cache: {1=1, 3=3}
cache.get(2);       // returns -1 (not found)
cache.put(4, 4);    // evicts key 1, cache: {3=3, 4=4}
cache.get(1);       // returns -1
cache.get(3);       // returns 3
cache.get(4);       // returns 4
```

## Constraints

- 1 <= capacity <= 3000
- 0 <= key <= 10^4
- 0 <= value <= 10^5
- At most 2 * 10^5 calls to get and put

## Key Insights

1. **Conflicting Requirements**: Need O(1) lookup (HashMap) AND O(1) recency tracking (ordered structure)
2. **Composite Data Structure**: HashMap + Doubly Linked List
3. **Critical Operation**: Moving existing node to front must be O(1)

## Why This Matters

**Asset Management**: Keeping recently accessed textures in GPU memory:
- 10,000 4K textures on canvas, only 50 fit in VRAM
- User pans viewport → load visible textures, evict least recent
- O(1) is critical for 60 FPS rendering

**Collaboration State**: Caching recently active objects for real-time sync:
- Thousands of objects on infinite canvas
- Track which objects user recently interacted with
- Prioritize sync for recently touched objects

## Related Problems

- LFU Cache (more complex eviction policy)
- Time-Based Key-Value Store (versioned access)
- Design Browser History (ordered traversal)
