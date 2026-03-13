# Advanced O(1) Data Structures

## Relevance

These are **system design primitives**—not mere algorithms, but micro-architecture challenges. They test your ability to **compose STL containers** to bypass individual limitations: combining HashMap's O(1) lookup with LinkedList's ordering, or Vector's random access with HashMap's deletion.

**In practice**: These patterns appear in caching systems, real-time collaboration, version control, undo/redo, analytics pipelines, and any system requiring guaranteed performance bounds.

---

## The Core Insight

> **No single STL container does everything in O(1).**
>
> The art is combining them so their strengths cover each other's weaknesses.

| Container | O(1) Strength | O(n) Weakness |
|-----------|---------------|---------------|
| `unordered_map` | Insert, delete, lookup | No ordering, no random access |
| `vector` | Random access, push_back | Delete from middle, find |
| `list` | Insert/delete anywhere (with iterator) | No random access, no find |

**Solution**: Use multiple containers with cross-references (iterators, indices).

---

## C++ STL Tools for Composition

```cpp
#include <unordered_map>
#include <unordered_set>
#include <list>
#include <vector>
#include <algorithm>      // upper_bound

// Iterator stability is CRITICAL
// std::list iterators remain valid after insert/erase elsewhere
// std::vector iterators are INVALIDATED by insert/erase

// Store iterator in map for O(1) access to list position
std::list<int> lst;
std::unordered_map<int, std::list<int>::iterator> keyToIter;

// Splice for O(1) move within or between lists
lst.splice(dest_pos, source_list, source_pos);

// For binary search in sorted vector
auto it = std::upper_bound(vec.begin(), vec.end(), target);
```

---

## Detection Patterns

### Advanced Data Structure Signals
| Signal | Structure |
|--------|-----------|
| "O(1) get, put, evict least recently used" | LRU Cache |
| "O(1) get, put, evict least frequently used" | LFU Cache |
| "O(1) insert, delete, getRandom" | RandomizedSet |
| "O(1) inc, dec, getMax, getMin" | All O'one |
| "get value at or before timestamp" | TimeMap |
| "get value at snapshot" | SnapshotArray |
| "probabilistic membership, no false negatives" | Bloom Filter |

### Keywords
- "O(1) all operations"
- "least recently/frequently"
- "random element"
- "max/min key"
- "versioned", "snapshot"
- "time-based"
- "probabilistic"

---

## The Composition Patterns

### Pattern 1: HashMap + Doubly Linked List
**Use for**: Ordering with O(1) access (LRU, LFU)
```
HashMap: Key → Iterator to list node
List: Maintains order (recent/frequent)

Access: HashMap gives iterator, list splice/move is O(1)
```

### Pattern 2: HashMap + Vector (Swap-and-Pop)
**Use for**: O(1) random access with deletion (RandomizedSet)
```
Vector: Values for random index access
HashMap: Value → Index in vector

Delete: Swap target with last, pop_back, update map
```

### Pattern 3: Bucket List
**Use for**: Tracking counts with O(1) max/min (All O'one)
```
List of Buckets: Each bucket has {count, set<keys>}
HashMap: Key → Iterator to bucket

Inc/Dec: Move key between adjacent buckets
Max/Min: Front/back of bucket list
```

### Pattern 4: Versioned Storage with Binary Search
**Use for**: Point-in-time queries (TimeMap, SnapshotArray)
```
Storage: Key → Vector of {timestamp/snap_id, value}
Query: Binary search (upper_bound - 1)

Only stores deltas, not full copies
```

### Pattern 5: Bit Array with Multiple Hashes
**Use for**: Probabilistic membership (Bloom Filter)
```
Bit array of size m
k hash functions

Insert: Set bits at h1(x), h2(x), ..., hk(x)
Query: Check if ALL those bits are set
```

---

## Mental Models

### LRU Cache Visualization
```
HashMap: {A→•, B→•, C→•}
              ↓    ↓    ↓
List:    [C] ↔ [B] ↔ [A]    (front = most recent)

Access A:
1. HashMap finds A's node in O(1)
2. Splice A to front in O(1)
3. List: [A] ↔ [C] ↔ [B]

Evict:
1. Remove back node (B) from list
2. Remove B from HashMap
```

### LFU Cache Visualization
```
FreqMap: {1 → [D, E], 2 → [B, C], 3 → [A]}
KeyMap:  {A→(val,3), B→(val,2), C→(val,2), D→(val,1), E→(val,1)}
minFreq: 1

Access D (freq 1→2):
1. Remove D from freq[1] list
2. Add D to freq[2] list
3. Update D's freq to 2
4. If freq[1] empty and minFreq==1, minFreq++
```

### Swap-and-Pop Visualization
```
Vector: [A, B, C, D, E]    indices: 0,1,2,3,4
Map:    {A→0, B→1, C→2, D→3, E→4}

Delete C (index 2):
1. Swap C with E:  [A, B, E, D, C]
2. Update map:     E→2
3. Pop back:       [A, B, E, D]
4. Erase C:        {A→0, B→1, E→2, D→3}
```

### Bloom Filter Visualization
```
Bit array: [0,0,0,0,0,0,0,0,0,0]  (m=10)

Insert "cat" (k=3 hashes):
h1("cat")=2, h2("cat")=5, h3("cat")=8
Bit array: [0,0,1,0,0,1,0,0,1,0]

Query "dog":
h1("dog")=1, h2("dog")=5, h3("dog")=7
Bits[1]=0 → Definitely NOT in set

Query "cat":
Bits[2]=1, Bits[5]=1, Bits[8]=1 → Probably in set
```

---

## Common Mistakes

1. **Iterator invalidation**
   ```cpp
   // std::vector iterators invalidate on insert/erase
   // std::list iterators remain valid (except erased node)

   // Right: Store list iterators in map
   std::unordered_map<int, std::list<int>::iterator> pos;
   ```

2. **Forgetting to update cross-references**
   ```cpp
   // When swapping in vector, update BOTH map entries
   nums[idx] = lastVal;
   valToIndex[lastVal] = idx;  // Don't forget this!
   ```

3. **Off-by-one in binary search**
   ```cpp
   // upper_bound returns first element > target
   // For <= target, use std::prev(it)
   auto it = std::upper_bound(vec.begin(), vec.end(), target);
   if (it == vec.begin()) return ""; // No element <= target
   return std::prev(it)->second;
   ```

4. **Empty container edge cases**
   ```cpp
   // Check before accessing front()/back()
   if (buckets.empty()) return "";
   ```

5. **Bloom filter: using wrong hash functions**
   ```cpp
   // Hash functions must be independent
   // Common trick: h_i(x) = h1(x) + i * h2(x)
   ```

---

## Complexity Summary

| Structure | Insert | Delete | Access | Special |
|-----------|--------|--------|--------|---------|
| LRU Cache | O(1) | O(1) | O(1) | Eviction O(1) |
| LFU Cache | O(1) | O(1) | O(1) | Eviction O(1) |
| RandomizedSet | O(1) | O(1) | - | getRandom O(1) |
| All O'one | O(1) | O(1) | - | getMax/Min O(1) |
| TimeMap | O(1) | - | O(log n) | Time-based lookup |
| SnapshotArray | O(1) | - | O(log s) | s = snapshots |
| Bloom Filter | O(k) | - | O(k) | Probabilistic |

---

## Interview Strategy

1. **Identify the impossible**: "Vector can't delete in O(1), map can't random access..."
2. **Propose composition**: "So I'll combine them with cross-references"
3. **Draw the data structures**: Show how they point to each other
4. **Walk through operations**: Trace insert, delete, special ops
5. **Discuss trade-offs**: Space overhead, implementation complexity

---

## When You See These in System Design

| System | Structure |
|--------|-----------|
| Browser cache | LRU Cache |
| CDN edge cache | LFU Cache |
| Load balancer (random selection) | RandomizedSet |
| Leaderboard | All O'one variant |
| Git/version control | Snapshot Array |
| Database MVCC | TimeMap |
| Spam filter, cache invalidation | Bloom Filter |

---

## Problems in This Category

| # | Problem | Composition | Key Insight |
|---|---------|-------------|-------------|
| 63 | LFU Cache | HashMap + List per frequency | Track minFreq for O(1) eviction |
| 64 | Insert Delete GetRandom | HashMap + Vector | Swap-and-pop idiom |
| 65 | All O'one | Bucket list + HashMap | Move keys between count buckets |
| 66 | Time Based Key-Value | HashMap + sorted Vector | Binary search on timestamps |
| 67 | Snapshot Array | Vector of deltas | Binary search on snap_id |
| 68 | Bloom Filter | Bit array + k hashes | Probabilistic, no false negatives |
