# LRU Cache - Solution

## Key/Value Semantics

Throughout this solution:
- **key** = resource identifier (e.g., page ID, texture ID, query hash)
- **value** = cached data for that resource (e.g., page content, pixel data, query result)

Example mental model: A GPU texture cache where `key=textureID` and `value=memoryAddress`. When the artist pans the viewport, recently viewed textures stay in VRAM; oldest-accessed textures get evicted to make room.

---

## The Core Insight

Need O(1) access (HashMap) AND O(1) recency tracking (Doubly Linked List). The composition of these two gives us the LRU cache:
- **HashMap**: O(1) lookup by key
- **Doubly Linked List**: O(1) move-to-front (with direct node pointer)

## Data Structure Design

```
HashMap: key → list iterator (or Node*)
Doubly Linked List: head (MRU) ←→ ... ←→ tail (LRU)

Access pattern:
┌─────────────────────────────────────────────────┐
│  HashMap                                        │
│  ┌─────┬─────┬─────┐                           │
│  │ k1  │ k2  │ k3  │  → iterators/pointers     │
│  └──┬──┴──┬──┴──┬──┘                           │
│     │     │     │                               │
│     ▼     ▼     ▼                               │
│  ┌─────────────────────────────────────────┐   │
│  │ HEAD ↔ [k1,v1] ↔ [k2,v2] ↔ [k3,v3] ↔ TAIL│   │
│  │  (MRU)                            (LRU)  │   │
│  └─────────────────────────────────────────┘   │
└─────────────────────────────────────────────────┘
```

## Why Doubly Linked List (Not Vector/Deque)?

| Operation | Vector | Deque | Doubly Linked List |
|-----------|--------|-------|-------------------|
| Remove from middle | O(n) shift | O(n) | O(1) with pointer |
| Insert at front | O(n) shift | O(1) | O(1) |
| Random access | O(1) | O(1) | O(n) - not needed |

For LRU, we need: remove from anywhere + insert at front. List wins.

---

## Implementation 1: Manual Node Management

```cpp
class LRUCache {
    struct Node {
        int key, value;
        Node *prev, *next;
        Node(int k = 0, int v = 0) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    std::unordered_map<int, Node*> cache;
    Node *head, *tail;  // Dummy sentinel nodes

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAfterHead(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToHead(Node* node) {
        remove(node);
        insertAfterHead(node);
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    int get(int key) {
        auto it = cache.find(key);
        if (it == cache.end()) return -1;
        moveToHead(it->second);
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            it->second->value = value;
            moveToHead(it->second);
            return;
        }

        Node* node = new Node(key, value);
        cache[key] = node;
        insertAfterHead(node);

        if (cache.size() > capacity) {
            Node* lru = tail->prev;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
    }
};
```

**Why Dummy Head/Tail?**
- No null checks for edge cases (empty list, single node)
- Uniform insert/remove code

---

## Implementation 2: std::list with splice (PREFERRED)

```cpp
class LRUCache {
    int capacity;
    std::list<std::pair<int, int>> cache;  // (key, value), front = MRU
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> lookup;

public:
    LRUCache(int cap) : capacity(cap) {}

    int get(int key) {
        auto it = lookup.find(key);
        if (it == lookup.end()) return -1;

        // O(1) move to front using splice - ZERO ALLOCATION
        cache.splice(cache.begin(), cache, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = lookup.find(key);
        if (it != lookup.end()) {
            it->second->second = value;
            cache.splice(cache.begin(), cache, it->second);
            return;
        }

        if (cache.size() >= capacity) {
            int evictKey = cache.back().first;
            lookup.erase(evictKey);
            cache.pop_back();
        }

        cache.emplace_front(key, value);
        lookup[key] = cache.begin();
    }
};
```

---

## THE CRITICAL DIFFERENCE: splice vs erase+push_front

**The Flawed Approach:**
```cpp
// BAD: Triggers heap deallocation + allocation
void moveToFront(list<T>::iterator it) {
    T value = *it;
    cache.erase(it);       // deallocates node
    cache.push_front(value); // allocates new node
}
```

**The Tech Lead Approach:**
```cpp
// GOOD: Zero allocation, O(1) pointer reassignment
void moveToFront(list<T>::iterator it) {
    cache.splice(cache.begin(), cache, it);
}
```

**Under the Hood of splice:**
```cpp
// What splice does internally (simplified):
void splice(iterator pos, list& other, iterator it) {
    // 1. Unlink 'it' from its current position
    it.node->prev->next = it.node->next;
    it.node->next->prev = it.node->prev;

    // 2. Link 'it' before 'pos'
    it.node->next = pos.node;
    it.node->prev = pos.node->prev;
    pos.node->prev->next = it.node;
    pos.node->prev = it.node;

    // NO malloc, NO free, just 6 pointer assignments
}
```

---

## Tech Lead Escalation: Thread Safety

### Level 1: Single Mutex (Naive)

```cpp
class ThreadSafeLRUCache {
    std::mutex mtx;
    LRUCache cache;

public:
    int get(int key) {
        std::lock_guard<std::mutex> lock(mtx);
        return cache.get(key);
    }

    void put(int key, int value) {
        std::lock_guard<std::mutex> lock(mtx);
        cache.put(key, value);
    }
};
```

**Problem**: All operations serialized. High contention under concurrent load.

### Level 2: Reader-Writer Lock

```cpp
class RWLockLRUCache {
    mutable std::shared_mutex rwMtx;  // C++17, or use shared_timed_mutex in C++14
    // Note: get() MODIFIES the list (moves to front), so it's NOT a pure read!
    // This means get() needs exclusive lock too - RW lock doesn't help here!
};
```

**Problem**: LRU cache modifies on read (recency update). Reader-Writer lock doesn't help.

### Level 3: Lock Striping (Production Pattern)

```cpp
template<typename K, typename V, size_t NumShards = 16>
class ShardedLRUCache {
    struct Shard {
        std::mutex mtx;
        LRUCache<K, V> cache;

        Shard(int capacityPerShard) : cache(capacityPerShard) {}
    };

    std::array<Shard, NumShards> shards;

    size_t getShard(const K& key) const {
        return std::hash<K>{}(key) % NumShards;
    }

public:
    ShardedLRUCache(int totalCapacity) {
        int perShard = (totalCapacity + NumShards - 1) / NumShards;
        for (auto& s : shards) {
            s = Shard(perShard);
        }
    }

    V get(const K& key) {
        size_t idx = getShard(key);
        std::lock_guard<std::mutex> lock(shards[idx].mtx);
        return shards[idx].cache.get(key);
    }

    void put(const K& key, const V& value) {
        size_t idx = getShard(key);
        std::lock_guard<std::mutex> lock(shards[idx].mtx);
        shards[idx].cache.put(key, value);
    }
};
```

**Trade-off**:
- Pro: Concurrent access to different shards
- Con: Per-shard capacity is approximate; total cache size varies

### Level 4: Lock-Free (Advanced)

```cpp
// Using atomic operations + hazard pointers
// Beyond typical interview scope, but mention:
// - Requires custom memory reclamation (epoch-based or hazard pointers)
// - Libraries: libcds, folly::ConcurrentHashMap
// - Real-world: Production LRU implementations uses lock-free techniques
```

---

## Tech Lead Escalation: Memory Allocation

**Problem**: Individual `new Node()` calls fragment the heap.

**Solution: Object Pool / Memory Pool**

```cpp
class NodePool {
    std::vector<Node> pool;
    std::stack<Node*> freeList;

public:
    NodePool(size_t capacity) : pool(capacity) {
        for (auto& node : pool) {
            freeList.push(&node);
        }
    }

    Node* allocate(int key, int value) {
        if (freeList.empty()) return nullptr;  // or grow
        Node* node = freeList.top();
        freeList.pop();
        node->key = key;
        node->value = value;
        return node;
    }

    void deallocate(Node* node) {
        freeList.push(node);
    }
};
```

**Benefits**:
- All nodes in contiguous memory (cache-friendly)
- Zero heap fragmentation
- Allocation/deallocation is O(1) with no system calls

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| get() | O(1) | - |
| put() | O(1) amortized | - |
| Total | - | O(capacity) |

**Why "amortized" for put?**
- HashMap rehash is O(n) worst case
- Use `reserve()` if capacity known

---

## Walkthrough Example

```
LRUCache(2)

put(1,1):
  List: [1:1]
  Map: {1→iter}

put(2,2):
  List: [2:2] ↔ [1:1]
  Map: {1→iter, 2→iter}

get(1): returns 1
  splice moves 1 to front
  List: [1:1] ↔ [2:2]

put(3,3):
  Over capacity! Evict tail (key=2)
  List: [3:3] ↔ [1:1]
  Map: {1→iter, 3→iter}

get(2): returns -1 (evicted)
```

---

## Common Interview Mistakes

1. **Using vector instead of list**: O(n) removal
2. **Forgetting to update map on eviction**: Memory leak + stale pointers
3. **erase + push_front instead of splice**: Unnecessary allocations
4. **No dummy nodes**: Complex edge case handling
5. **Not storing key in node**: Can't remove from map during eviction
