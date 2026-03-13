# Recognition Patterns - LRU Cache

## When to Apply This Pattern

1. **Fixed capacity** with eviction policy
2. **O(1) access requirement** for both read and write
3. **Recency tracking** - most/least recently used
4. **Cache/buffer management** scenarios

## Pattern Signals

- "Design a cache with limited size"
- "Evict least recently used"
- "O(1) get and put"
- "Recently accessed items should be kept"
- "Asset management with memory limits"

## The Composite Data Structure Pattern

**Core Insight**: When single data structure can't meet all requirements, COMPOSE multiple:

```
Requirement 1: O(1) lookup by key       → HashMap
Requirement 2: O(1) ordered insertion   → Linked List
Requirement 3: O(1) removal from middle → Doubly Linked List

Solution: HashMap<Key, ListIterator> + DoublyLinkedList<Key,Value>
```

## Data Structure Composition Table

| Problem | Requirement A | Requirement B | Composition |
|---------|--------------|---------------|-------------|
| LRU Cache | O(1) lookup | O(1) recency | HashMap + DLL |
| LFU Cache | O(1) lookup | O(1) frequency | HashMap + HashMap<freq, DLL> |
| Insert/Delete/Random | O(1) lookup | O(1) random | HashMap + Vector |
| All O(1) | O(1) lookup | O(1) min/max | HashMap + DLL + freq buckets |

## Critical C++ Knowledge

### 1. std::list::splice
```cpp
// O(1) move node within same list - NO allocation
list.splice(list.begin(), list, iterator);
```

### 2. Iterator Stability
```cpp
// std::list iterators remain valid after insert/erase (except erased element)
// std::vector iterators invalidated on insert/erase
// This is WHY we use list for LRU
```

### 3. Storing Iterators in Map
```cpp
// Legal and common pattern
unordered_map<int, list<pair<int,int>>::iterator> lookup;
// Iterator remains valid as long as element exists
```

## Interview Escalation Points

### "How would you make this thread-safe?"

1. **Simple**: Single mutex (serializes all access)
2. **Better**: Lock striping (shard by hash)
3. **Advanced**: Lock-free with hazard pointers

### "What about memory allocation overhead?"

1. **Problem**: Each node is separate heap allocation
2. **Solution**: Object pool / arena allocator
3. **Trade-off**: Fixed max capacity, but O(1) true allocation

### "What if values are large objects?"

1. **Store pointers**: `list<pair<int, Value*>>` or `unique_ptr`
2. **Separate storage**: Map stores index into contiguous array
3. **Move semantics**: `emplace` instead of copy

## Related Problems

| Problem | Key Difference |
|---------|----------------|
| LFU Cache | Evict least frequent, not least recent |
| TTL Cache | Evict by expiration time |
| Bounded Buffer | Producer-consumer, not key-value |
| Browser History | Bidirectional traversal |

## Complexity Summary

| Operation | Time | Notes |
|-----------|------|-------|
| get(key) | O(1) | Hash lookup + splice |
| put(key, val) | O(1)* | *Amortized due to hash rehash |
| Space | O(n) | n = capacity |

## Interview Tips

1. **Start with requirements**: "I need O(1) lookup AND O(1) move-to-front"
2. **Explain composition**: "HashMap alone can't track order, List alone can't do O(1) lookup"
3. **Draw the structure**: Visual of HashMap pointing into List
4. **Mention splice**: Shows deep C++ knowledge
5. **Discuss eviction**: "Tail of list is LRU, remove and erase from map"
