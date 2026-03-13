# LFU Cache - Solution

## Key/Value Semantics

Throughout this solution:
- **key** = resource identifier (e.g., content ID, API endpoint hash, user ID)
- **value** = cached data for that resource (e.g., media chunk, JSON response, user profile)
- **frequency** = how many times this resource has been accessed

Example mental model: A CDN cache where `key=videoChunkID` and `value=chunkData`. A viral video (accessed 10,000 times) stays cached even during brief periods of no access, while a rarely-viewed video (accessed twice) gets evicted first.

---

## The Core Insight

Need to track: (1) key→value, (2) key→frequency, (3) keys at each frequency, (4) minimum frequency. Use three HashMaps + multiple doubly-linked lists.

## Data Structure Design

```
keyToNode: key → {value, freq, iterator}
freqToList: freq → doubly-linked list of keys at this frequency
minFreq: current minimum frequency
```

## Operations

### Get(key)
```
1. If key not in keyToNode: return -1
2. Increment frequency of this key:
   a. Remove from old freq list
   b. Add to new freq list (at head = most recent)
   c. Update minFreq if needed
3. Return value
```

### Put(key, value)
```
1. If capacity == 0: return
2. If key exists:
   a. Update value
   b. Call get(key) to update frequency
3. Else (new key):
   a. If at capacity:
      - Evict from minFreq list (tail = least recent)
   b. Insert new key with freq = 1
   c. minFreq = 1
```

## Why Multiple Lists?

- **LRU**: Single list ordered by recency
- **LFU**: Multiple lists, one per frequency, each ordered by recency within that frequency

When evicting, go to minFreq list, evict tail (least recently used among least frequently used).

## Complexity Analysis

**All operations: O(1)**
- HashMap lookups: O(1)
- List operations: O(1) with iterators

**Space: O(capacity)**

## C++ Implementation

```cpp
class LFUCache {
    struct Node {
        int key, value, freq;
    };

    int capacity, minFreq;
    unordered_map<int, list<Node>::iterator> keyToIter;
    unordered_map<int, list<Node>> freqToList;

    void touch(list<Node>::iterator it) {
        int freq = it->freq;
        int key = it->key, val = it->value;

        freqToList[freq].erase(it);
        if (freqToList[freq].empty()) {
            freqToList.erase(freq);
            if (minFreq == freq) minFreq++;
        }

        freqToList[freq + 1].push_front({key, val, freq + 1});
        keyToIter[key] = freqToList[freq + 1].begin();
    }

public:
    LFUCache(int cap) : capacity(cap), minFreq(0) {}

    int get(int key) {
        if (!keyToIter.count(key)) return -1;
        auto it = keyToIter[key];
        int val = it->value;
        touch(it);
        return val;
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        if (keyToIter.count(key)) {
            keyToIter[key]->value = value;
            touch(keyToIter[key]);
            return;
        }

        if (keyToIter.size() == capacity) {
            auto& list = freqToList[minFreq];
            int evictKey = list.back().key;
            list.pop_back();
            if (list.empty()) freqToList.erase(minFreq);
            keyToIter.erase(evictKey);
        }

        minFreq = 1;
        freqToList[1].push_front({key, value, 1});
        keyToIter[key] = freqToList[1].begin();
    }
};
```

## Walkthrough Example

```
LFUCache(2)

put(1,1): keyToIter={1}, freq[1]=[1], minFreq=1
put(2,2): keyToIter={1,2}, freq[1]=[2,1], minFreq=1
get(1):   touch(1): freq[1]=[2], freq[2]=[1], minFreq=1
          return 1
put(3,3): evict from minFreq=1: evict key=2
          keyToIter={1,3}, freq[1]=[3], freq[2]=[1], minFreq=1
get(2):   not found, return -1
get(3):   touch(3): freq[1]=[], freq[2]=[3,1], minFreq=2
          return 3
```

## Key Insight: Updating minFreq

- When incrementing freq: if old freq list becomes empty AND minFreq equals old freq, increment minFreq
- When adding new key: minFreq = 1 (new keys have freq 1)
- When evicting: minFreq list won't be empty after eviction (we just evict from it, then add new key with freq 1)

---

# TECH LEAD ESCALATION

## The Interview Trap: Node Allocation in touch()

The naive implementation uses `erase + push_front`:

```cpp
void touch(list<Node>::iterator it) {
    int freq = it->freq;
    int key = it->key, val = it->value;

    freqToList[freq].erase(it);        // DEALLOCATES node
    // ...
    freqToList[freq + 1].push_front({key, val, freq + 1});  // ALLOCATES new node
    keyToIter[key] = freqToList[freq + 1].begin();
}
```

**What happens under the hood:**
1. `erase(it)` → calls `~Node()` destructor, frees heap memory
2. `push_front(...)` → allocates new heap memory, calls constructor
3. Result: 2 system calls (free + malloc), cache pollution, fragmentation

**The fix: std::list::splice works ACROSS lists of the same type:**

```cpp
void touch(list<Node>::iterator it) {
    int freq = it->freq;
    it->freq = freq + 1;  // Modify in place

    // Move node from freq list to freq+1 list - ZERO allocation
    freqToList[freq + 1].splice(freqToList[freq + 1].begin(),
                                 freqToList[freq],
                                 it);

    // Clean up empty source list
    if (freqToList[freq].empty()) {
        freqToList.erase(freq);
        if (minFreq == freq) minFreq++;
    }

    // Iterator is STILL VALID - it now lives in the new list
    // No need to update keyToIter[key]!
}
```

**Why splice works between lists:**
- `std::list<T>::splice(pos, other_list, it)` moves node from `other_list` to `this`
- Both lists must have the same element type `T`
- The operation is O(1): just relinks 6 pointers
- The iterator remains valid, pointing to the same node (now in a different list)

**The critical insight:** After splice, `keyToIter[key]` still points to the valid node. No update needed. This is why storing iterators is so powerful.

## Memory Layout: The Fragmentation Problem

LFU is worse than LRU for memory because:

```
LRU: 1 list with N nodes → contiguous-ish allocation
LFU: M lists (one per frequency) with total N nodes → scattered allocation

Frequency buckets in memory:
  [list header for freq=1] → Node → Node → ...
  [list header for freq=2] → Node → Node → ...
  [list header for freq=3] → Node → Node → ...

Each std::list has ~24 bytes overhead (head, tail, size)
Each Node allocated separately → heap fragmentation
```

**Production optimization: Unified node pool**

```cpp
class LFUCachePooled {
    struct Node {
        int key, value, freq;
        int prev, next;  // Indices, not pointers
        int freqPrev, freqNext;  // For per-frequency list
    };

    std::vector<Node> pool;  // Pre-allocated, contiguous
    std::vector<int> freeList;  // Indices of available nodes

    // Embed the frequency list heads inside the pool
    // Node 0 = dummy head for all-nodes list
    // Nodes 1..maxFreq = dummy heads for freq lists
};
```

Benefits:
- Single allocation for entire cache
- Cache-friendly sequential access patterns
- No heap fragmentation
- Predictable memory footprint

## Thread Safety Escalation

LFU is harder to make concurrent than LRU:

### Level 1: Single Mutex (Naive)
```cpp
class ConcurrentLFU {
    std::mutex mtx;
    LFUCache cache;

    int get(int key) {
        std::lock_guard<std::mutex> lock(mtx);
        return cache.get(key);
    }
};
```
Problem: Serializes all access. 1000 QPS max on typical hardware.

### Level 2: Reader-Writer Lock - DOESN'T HELP
```cpp
class ConcurrentLFU {
    std::shared_mutex mtx;  // C++17, but concept applies

    int get(int key) {
        // CAN'T use shared_lock because get() modifies:
        // - The frequency of the key
        // - The minFreq variable
        // - The frequency bucket lists
        std::unique_lock<std::shared_mutex> lock(mtx);
        return cache.get(key);
    }
};
```
**Why it fails:** `get()` mutates state. Every operation is a write.

### Level 3: Lock Striping - COMPLEX
Unlike LRU where you can shard by key, LFU has shared state:
- `minFreq` is global
- Frequency buckets are shared across all keys

Approach: Shard by key, but with per-shard minFreq:
```cpp
class ShardedLFU {
    static const int NUM_SHARDS = 16;

    struct Shard {
        std::mutex mtx;
        int minFreq;
        std::unordered_map<int, ...> keyToNode;
        std::unordered_map<int, std::list<int>> freqToList;
    };

    std::array<Shard, NUM_SHARDS> shards;

    Shard& getShard(int key) {
        return shards[std::hash<int>{}(key) % NUM_SHARDS];
    }
};
```

Tradeoff: Each shard has independent frequency tracking. A key in shard A with freq=10 may be evicted while shard B has keys with freq=2. Global LFU semantics are lost, but per-shard LFU is preserved.

### Level 4: Lock-Free - Research Territory
True lock-free LFU requires:
- Atomic frequency updates
- Lock-free linked list operations
- Memory reclamation (hazard pointers / epoch-based)
- Consensus on minFreq

This is active research. Most production systems use Level 3.

## Interview Discussion Points

**Q: "LFU vs LRU - when to use which?"**

| Aspect | LRU | LFU |
|--------|-----|-----|
| Eviction policy | Least recently used | Least frequently used |
| Burst resistance | Poor (one scan evicts hot items) | Good (frequency protects hot items) |
| Adaptability | Fast (immediately responds to pattern changes) | Slow (frequency takes time to build) |
| Memory overhead | Lower (single list) | Higher (multiple lists + frequency counters) |
| Implementation complexity | Simpler | More complex |

**Q: "What if access patterns change?"**

LFU problem: An item accessed 1000 times yesterday, 0 times today, still has freq=1000. It will never be evicted even if no longer relevant.

**Solution: Decaying LFU (Window-based frequency)**
```cpp
void touch(int key) {
    // Decay all frequencies periodically
    if (++operationCount % DECAY_INTERVAL == 0) {
        for (auto& [k, node] : keyToNode) {
            node.freq = node.freq / 2;  // Exponential decay
        }
        rebuildFrequencyBuckets();  // O(n) but infrequent
    }
    // Normal frequency increment
    incrementFreq(key);
}
```

**Q: "How would you implement O(1) getMinKey/getMaxKey?"**

Already O(1) in our design:
- `getMinKey()`: Return any key from `freqToList[minFreq].back()`
- `getMaxKey()`: Track `maxFreq` similarly, return from `freqToList[maxFreq].front()`

**Q: "What if frequency overflows?"**

For 32-bit int, accessing a key 2 billion times takes ~70 years at 1000 QPS. Not a practical concern. But if you want to be thorough:
```cpp
void touch(int key) {
    if (keyToNode[key].freq == INT_MAX) {
        // Option 1: Saturate
        return;

        // Option 2: Global decay (expensive but correct)
        decayAllFrequencies();
    }
    keyToNode[key].freq++;
}
