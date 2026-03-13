# Patterns to Recognize - LRU Cache

## Pattern Category
**Data Structure Design** combining HashMap + Doubly Linked List

## Recognition Triggers

1. **"O(1) get and put"** - Need hash map
2. **"Least Recently Used"** - Need ordering by access time
3. **"Evict"** - Need efficient removal from one end

## Why This Combination?

| Operation | HashMap Alone | LinkedList Alone | HashMap + DLL |
|-----------|---------------|------------------|---------------|
| Get by key | O(1) | O(n) | O(1) |
| Move to front | - | O(1) if have pointer | O(1) |
| Remove from middle | - | O(1) if have pointer | O(1) |
| Evict LRU | O(n) to find | O(1) from tail | O(1) |

## Data Structure Design

```
HashMap: key → Node*
Doubly Linked List: head ←→ node ←→ node ←→ tail
                    (MRU)                   (LRU)

Node contains: key, value, prev*, next*
```

## Why Store Key in Node?

When evicting, we need to:
1. Remove tail node from list
2. Remove corresponding entry from map

To do step 2, we need the key, so we store it in the node.

## Operations Breakdown

### Get(key)
```
1. If key not in map: return -1
2. Move node to head (mark as recently used)
3. Return node->value
```

### Put(key, value)
```
1. If key exists:
   - Update value
   - Move to head
2. Else:
   - Create new node
   - Add to head
   - Add to map
   - If over capacity:
     - Remove tail node
     - Delete from map using tail->key
```

## Sentinel Nodes (Dummy Head/Tail)

Using dummy head and tail simplifies code:
- No null checks for edge cases
- head->next is always the MRU
- tail->prev is always the LRU

```
[HEAD] ←→ [Node1] ←→ [Node2] ←→ [TAIL]
  dummy                           dummy
```

## Time & Space

- Time: O(1) for both get and put
- Space: O(capacity) for the cache

## Related Problems

- LFU Cache (Least Frequently Used)
- Design HashMap
- All O(1) Data Structure

## Interview Discussion Points

1. **Senior/lead level question**
   - Tests data structure design skills
   - Combines multiple concepts
   - May ask for thread-safe version

2. **Why doubly linked list, not singly?**
   - Need O(1) removal from middle
   - Singly linked needs predecessor (O(n) to find)
   - Doubly: node->prev and node->next available

3. **Why not use std::list?**
   - Can use it! `std::list<pair<int, int>>`
   - But need `splice()` for O(1) move
   - Manual implementation shows understanding

4. **Thread safety extension?**
   - Add mutex locks
   - Consider read-write locks for get
   - Lock-free is possible but complex

## C++11 Specific Notes

```cpp
#include <unordered_map>
#include <list>  // Alternative to manual DLL

// Option 1: Use std::list (simpler but less control)
struct LRUCache {
    int capacity;
    std::list<std::pair<int, int>> cache;  // {key, value}
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map;

    int get(int key) {
        if (map.find(key) == map.end()) return -1;
        // Move to front using splice (O(1))
        cache.splice(cache.begin(), cache, map[key]);
        return map[key]->second;
    }
};

// Option 2: Manual doubly linked list (more control, shows understanding)
struct Node {
    int key, value;
    Node *prev, *next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

std::unordered_map<int, Node*> map;
Node *head, *tail;  // Sentinel nodes
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Key Lookup** | `std::unordered_map<int, Node*>` | O(1) average lookup |
| **Order Tracking** | `std::list` or manual DLL | O(1) move to front |
| **Splice** | `list::splice()` | O(1) node relocation |
| **Iterators** | `list::iterator` | Stable across modifications |

**Note:** `std::list::splice()` is the key to O(1) with STL. It moves nodes without copying.

## Interview Tips

1. **Draw the data structure** before coding
2. **Use helper functions**: `moveToHead()`, `removeNode()`, `addToHead()`
3. **Consider sentinel nodes** for cleaner code
4. **Test edge cases**: capacity 1, eviction scenarios
