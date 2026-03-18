# LRU Cache - Solution

## The Core Insight

Need O(1) access (HashMap) AND O(1) recency tracking (Doubly Linked List). Combine them: HashMap stores key → list node, list maintains recency order.

## Data Structure Design

```
HashMap: key → Node*
Doubly Linked List: head (most recent) ←→ ... ←→ tail (least recent)

Node {
    int key, value;
    Node *prev, *next;
}
```

## Why Doubly Linked List?

- O(1) removal from any position (given pointer)
- O(1) insertion at head
- Maintains order (head = most recent, tail = least recent)

## Algorithm

### Get(key)
```
1. If key not in map: return -1
2. Move node to head (mark as recently used)
3. Return node.value
```

### Put(key, value)
```
1. If key exists:
   a. Update value
   b. Move node to head
2. Else:
   a. Create new node
   b. Add to map and to head
   c. If over capacity:
      - Remove tail (least recent)
      - Remove from map
```

### Helper: Move to Head
```
1. Remove node from current position
2. Insert at head
```

### Walkthrough Example

```
LRUCache(2)

put(1,1): map={1:N1}, list: [N1]
put(2,2): map={1:N1,2:N2}, list: [N2,N1]
get(1):   move N1 to head, list: [N1,N2], return 1
put(3,3): over capacity!
          remove N2 (tail), map={1:N1,3:N3}, list: [N3,N1]
get(2):   not found, return -1
```

## Complexity Analysis

**All operations: O(1)**
- HashMap: O(1) lookup
- List operations: O(1) with direct node pointers

**Space: O(capacity)**

## C++ Implementation

```cpp
class LRUCache {
    struct Node {
        int key, value;
        Node *prev, *next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<int, Node*> cache;
    Node *head, *tail;  // Dummy nodes

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertHead(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToHead(Node* node) {
        remove(node);
        insertHead(node);
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (!cache.count(key)) return -1;
        Node* node = cache[key];
        moveToHead(node);
        return node->value;
    }

    void put(int key, int value) {
        if (cache.count(key)) {
            cache[key]->value = value;
            moveToHead(cache[key]);
        } else {
            Node* node = new Node(key, value);
            cache[key] = node;
            insertHead(node);

            if (cache.size() > capacity) {
                Node* lru = tail->prev;
                remove(lru);
                cache.erase(lru->key);
                delete lru;
            }
        }
    }
};
```

## Why Dummy Head and Tail?

Simplifies edge cases:
- Empty list: head→tail (no null checks)
- Remove any node: prev and next always exist
- Insert at head: head→newNode→... (uniform code)

## Edge Cases

1. **Capacity 1**: Every put evicts previous
2. **Get non-existent**: Return -1, don't modify list
3. **Update existing key**: Update value, move to head
4. **Put then immediate get**: Should return value

## Alternative: std::list with splice

```cpp
class LRUCache {
    int capacity;
    list<pair<int, int>> cache;  // (key, value)
    unordered_map<int, list<pair<int,int>>::iterator> map;

public:
    int get(int key) {
        if (!map.count(key)) return -1;
        cache.splice(cache.begin(), cache, map[key]);  // O(1) move
        return map[key]->second;
    }

    void put(int key, int value) {
        if (map.count(key)) {
            cache.splice(cache.begin(), cache, map[key]);
            map[key]->second = value;
        } else {
            cache.push_front({key, value});
            map[key] = cache.begin();
            if (cache.size() > capacity) {
                map.erase(cache.back().first);
                cache.pop_back();
            }
        }
    }
};
```

### Why splice Instead of erase + push_front

`splice` moves a list node by relinking 6 pointers — no heap allocation or
deallocation. `erase` + `push_front` deallocates the old node and allocates a
new one, causing unnecessary system calls and heap fragmentation.

Under the hood, `splice(pos, list, it)` does:
```
1. Unlink 'it' from its current neighbors (4 pointer updates)
2. Insert 'it' before 'pos' (4 pointer updates, but 2 overlap)
Total: 6 pointer assignments, zero malloc/free
```

The iterator `it` remains valid after splice — it still points to the same node,
which now lives at a different position in the list. This is why storing iterators
in the map works: they never invalidate.

For the complete internal mechanics of splice, memory pool optimizations, and
thread safety escalation for LRU caches, see problem 62 (LRU Cache) in category
13 (Advanced O(1) Data Structures).
