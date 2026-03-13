# All O(1) Data Structure - Solution

## The Core Insight

**Bucket List Pattern**: Use a doubly-linked list of buckets, each bucket holds keys with same count. HashMap maps key → bucket node.

## Data Structure Design

```
Bucket {
    int count;
    unordered_set<string> keys;
    Bucket *prev, *next;
}

keyToBucket: key → Bucket*
head, tail: dummy nodes for bucket list (head.count = 0, tail.count = ∞)
```

Buckets ordered by count: head ↔ bucket(1) ↔ bucket(2) ↔ ... ↔ tail

## Operations

### Inc(key)
```
If key not in map:
  If no bucket with count 1 after head:
    Create bucket(1) after head
  Add key to bucket(1)
Else:
  bucket = keyToBucket[key]
  If no next bucket OR next bucket's count != bucket.count + 1:
    Create bucket(count+1) after current bucket
  Move key from bucket to next bucket
  If old bucket empty: remove it
Update keyToBucket[key]
```

### Dec(key)
```
bucket = keyToBucket[key]
If bucket.count == 1:
  Remove key from bucket and map
Else:
  If no prev bucket OR prev bucket's count != bucket.count - 1:
    Create bucket(count-1) before current bucket
  Move key from bucket to prev bucket
  Update keyToBucket[key]
If old bucket empty: remove it
```

### GetMaxKey()
```
If tail.prev == head: return "" (no keys)
Return any key from tail.prev.keys
```

### GetMinKey()
```
If head.next == tail: return "" (no keys)
Return any key from head.next.keys
```

## Complexity Analysis

**All operations: O(1)**
- HashMap lookup: O(1)
- Bucket insertion/deletion: O(1) (linked list)
- Key movement between buckets: O(1) (unordered_set)

**Space: O(n)**

## C++ Implementation (Simplified)

```cpp
class AllOne {
    struct Bucket {
        int count;
        unordered_set<string> keys;
        Bucket *prev, *next;
        Bucket(int c) : count(c), prev(nullptr), next(nullptr) {}
    };

    unordered_map<string, Bucket*> keyToBucket;
    Bucket *head, *tail;

    void removeBucket(Bucket* b) {
        b->prev->next = b->next;
        b->next->prev = b->prev;
        delete b;
    }

    Bucket* insertBucketAfter(Bucket* prev, int count) {
        Bucket* b = new Bucket(count);
        b->next = prev->next;
        b->prev = prev;
        prev->next->prev = b;
        prev->next = b;
        return b;
    }

public:
    AllOne() {
        head = new Bucket(0);
        tail = new Bucket(INT_MAX);
        head->next = tail;
        tail->prev = head;
    }

    void inc(string key) {
        if (!keyToBucket.count(key)) {
            if (head->next->count != 1) {
                insertBucketAfter(head, 1);
            }
            head->next->keys.insert(key);
            keyToBucket[key] = head->next;
        } else {
            Bucket* b = keyToBucket[key];
            if (b->next->count != b->count + 1) {
                insertBucketAfter(b, b->count + 1);
            }
            b->next->keys.insert(key);
            keyToBucket[key] = b->next;
            b->keys.erase(key);
            if (b->keys.empty()) removeBucket(b);
        }
    }

    void dec(string key) {
        Bucket* b = keyToBucket[key];
        b->keys.erase(key);

        if (b->count == 1) {
            keyToBucket.erase(key);
        } else {
            if (b->prev->count != b->count - 1) {
                insertBucketAfter(b->prev, b->count - 1);
            }
            b->prev->keys.insert(key);
            keyToBucket[key] = b->prev;
        }

        if (b->keys.empty()) removeBucket(b);
    }

    string getMaxKey() {
        return tail->prev == head ? "" : *tail->prev->keys.begin();
    }

    string getMinKey() {
        return head->next == tail ? "" : *head->next->keys.begin();
    }
};
```

## Key Insight: Adjacent Counts

Counts in the bucket list may not be consecutive (1, 3, 7, ...). When incrementing/decrementing:
- Check if adjacent bucket has the target count
- If not, create new bucket
- Buckets are created/destroyed dynamically

---

# TECH LEAD ESCALATION

## The Interview Trap: Pointer vs Iterator Invalidation

**Difference between raw pointers and std::list iterators:**

This problem uses raw pointers for buckets:
```cpp
unordered_map<string, Bucket*> keyToBucket;
```

Raw pointers never invalidate (unless you delete the object). This is why the implementation works. But it requires manual memory management.

**Alternative with std::list:**
```cpp
class AllOneSTL {
    struct Bucket {
        int count;
        unordered_set<string> keys;
    };

    list<Bucket> buckets;
    unordered_map<string, list<Bucket>::iterator> keyToBucket;
    // Iterators remain valid through list operations (except erase of that element)
};
```

**Why list iterators work:**
- `std::list::push_front/push_back` doesn't invalidate existing iterators
- `std::list::erase(it)` only invalidates `it`, not other iterators
- `std::list::splice` preserves iterator validity (moves the node)

**The trap:** If you used `std::vector<Bucket>` instead:
```cpp
vector<Bucket> buckets;
unordered_map<string, int> keyToBucketIdx;  // Index into vector

// PROBLEM: inserting bucket in middle shifts all indices
// All indices in keyToBucketIdx become stale!
```

## Memory Layout: Set-per-Bucket Overhead

Each bucket contains `unordered_set<string> keys`:

```
Bucket(count=5):
  unordered_set overhead: ~56 bytes (hash table internals)
  + bucket array (power of 2 size)
  + each entry in set: string + node overhead

For N keys with M distinct counts:
  - M buckets × 56 bytes = 56M bytes overhead
  - Plus actual key storage
```

**Production optimization: Use indices instead of sets**

```cpp
class AllOneIndexed {
    vector<string> allKeys;              // All keys contiguously
    unordered_map<string, int> keyToIdx; // key → index in allKeys

    struct Bucket {
        int count;
        int startIdx, endIdx;  // Range in allKeys belonging to this bucket
    };
    list<Bucket> buckets;

    // Moving key between buckets: swap within allKeys, adjust ranges
};
```

This eliminates per-bucket hash table overhead but complicates the logic.

## Structural Comparison: AllO(1) vs LFU

Both use "buckets by count" but serve different purposes:

| Aspect | All O(1) | LFU Cache |
|--------|----------|-----------|
| Purpose | Track min/max key counts | Cache with frequency-based eviction |
| Eviction | None | LFU when capacity reached |
| Get value | Not stored (just counting) | Returns cached value |
| Access updates | inc()/dec() explicit | get() implicitly increments |
| Min tracking | getMinKey() returns any | minFreq for eviction target |

**Code reuse opportunity:**

```cpp
template<typename Key, typename Value = void>
class CountingStructure {
    // If Value = void, this is AllO(1)
    // If Value = actual type, this is LFU-like

    struct Entry {
        Key key;
        typename std::conditional<std::is_void<Value>::value,
                                   char,  // Placeholder
                                   Value>::type value;
        int count;
    };
};
```

## Thread Safety Escalation

### Level 1: Single Mutex (Naive)
```cpp
class ConcurrentAllOne {
    std::mutex mtx;
    AllOne data;

    void inc(const string& key) {
        std::lock_guard<std::mutex> lock(mtx);
        data.inc(key);
    }
    // All ops take exclusive lock
};
```

### Level 2: Reader-Writer Lock

```cpp
class ConcurrentAllOne {
    std::shared_mutex mtx;

    void inc(const string& key) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        data.inc(key);  // Write
    }

    string getMaxKey() {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return data.getMaxKey();  // Read-only
    }
};
```

**Benefit:** getMaxKey() and getMinKey() are truly read-only. Multiple readers can proceed concurrently.

### Level 3: Lock-Free Max/Min Tracking

Separate the hot path (max/min queries) from cold path (inc/dec):

```cpp
class LockFreeQueries {
    std::atomic<string*> cachedMax{nullptr};
    std::atomic<string*> cachedMin{nullptr};
    std::mutex writeMtx;

    void inc(const string& key) {
        std::lock_guard<std::mutex> lock(writeMtx);
        data.inc(key);
        // Update atomic pointers (with proper memory management)
        updateCachedExtremes();
    }

    string getMaxKey() {
        string* p = cachedMax.load(std::memory_order_acquire);
        return p ? *p : "";  // Wait-free read
    }
};
```

**Tradeoff:** Writes must update cache. Reads are wait-free but may see slightly stale data.

## Interview Discussion Points

**Q: "What if counts can overflow?"**

```cpp
void inc(const string& key) {
    if (keyToBucket.count(key)) {
        Bucket* b = keyToBucket[key];
        if (b->count == INT_MAX) {
            // Option 1: Saturate (don't increment further)
            return;
            // Option 2: Use 64-bit counts
            // Option 3: Reset all counts (loses relative ordering)
        }
    }
    // ...
}
```

**Q: "How to support getRandomKey() with O(1)?"**

Need uniform random selection across all keys. Options:

1. **Maintain separate vector of all keys** (like RandomizedSet)
   ```cpp
   vector<string> allKeys;  // For random access
   // inc/dec must update allKeys too
   ```

2. **Two-phase random:**
   ```cpp
   string getRandom() {
       // Phase 1: Pick random bucket (weighted by size)
       // Phase 2: Pick random key from that bucket
       // Not uniform unless weighted properly!
   }
   ```

**Q: "What if we need top-K instead of just max?"**

Current structure only gives O(1) for single max/min. For top-K:
- Traverse K buckets from tail: O(K + total keys in those buckets)
- Or maintain separate heap: O(log N) per update but O(K log K) for top-K query

**Q: "Difference from LeetCode 432 (All O(1)) vs 460 (LFU Cache)?"**

- 432 (All O(1)): Inc/Dec/GetMax/GetMin on string keys. No values, no eviction.
- 460 (LFU Cache): Get/Put on int keys with int values. Eviction policy. Get implicitly increments.

The bucket structure is nearly identical; LFU adds:
- Value storage
- Capacity tracking
- Eviction logic on put()
- Implicit frequency increment on get()
