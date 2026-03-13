# Hash Table Implementation - Patterns

## Pattern Category
**Foundational Data Structure Design**

## When You Need a Custom Hash Table

### Detection Signals

1. **Interview explicitly asks**: "Implement without built-in hash table"
2. **Memory constraints**: Need control over memory layout
3. **Custom hash function**: Domain-specific hashing requirements
4. **Performance tuning**: Need specific collision resolution
5. **Educational context**: Understanding internals

### You DON'T Need Custom Implementation When

- Standard library `unordered_map` suffices
- No explicit restriction on built-ins
- Focus is on algorithm, not data structure

## Core Components Pattern

### 1. Storage Array

```cpp
// Chaining: array of lists
vector<list<pair<int,int>>> buckets;

// Open addressing: array of entries
struct Entry { int key, value; bool occupied, deleted; };
vector<Entry> table;
```

### 2. Hash Function

```cpp
int hash(int key) {
    return key % numBuckets;  // Simple modulo
}

// Better distribution for integers
int hash(int key) {
    key = ((key >> 16) ^ key) * 0x45d9f3b;
    key = ((key >> 16) ^ key) * 0x45d9f3b;
    key = (key >> 16) ^ key;
    return key % numBuckets;
}
```

### 3. Collision Resolution

**Chaining Pattern:**
```cpp
void put(int key, int value) {
    int idx = hash(key);
    for (auto& [k, v] : buckets[idx]) {
        if (k == key) { v = value; return; }
    }
    buckets[idx].push_back({key, value});
}
```

**Linear Probing Pattern:**
```cpp
void put(int key, int value) {
    int idx = hash(key);
    while (table[idx].occupied && table[idx].key != key) {
        idx = (idx + 1) % capacity;
    }
    table[idx] = {key, value, true, false};
}
```

## Design Choices

| Aspect | Chaining | Open Addressing |
|--------|----------|-----------------|
| Implementation | Simpler | More complex |
| Memory | Pointer overhead | Contiguous, cache-friendly |
| Deletion | Easy | Needs tombstones |
| Load factor | Can exceed 1.0 | Must stay < 1.0 |
| Clustering | No | Yes (linear probing) |

## Resizing Pattern

```cpp
void resize() {
    int newCapacity = capacity * 2;
    vector<list<pair<int,int>>> newBuckets(newCapacity);

    for (auto& bucket : buckets) {
        for (auto& [key, value] : bucket) {
            int newIdx = key % newCapacity;
            newBuckets[newIdx].push_back({key, value});
        }
    }

    buckets = std::move(newBuckets);
    capacity = newCapacity;
}
```

## Prime Number Bucket Size

Using prime number of buckets reduces collision patterns:

```cpp
// Good sizes: 53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, ...
int getNextPrime(int n) {
    // Return smallest prime >= n
}
```

## Interview Tips

1. **Start with chaining**: Simpler to implement correctly
2. **Use simple hash first**: `key % size` is fine for interview
3. **Mention trade-offs**: Show you understand alternatives
4. **Discuss resizing**: Even if not implementing it
5. **Handle edge cases**: Empty table, duplicate keys, remove non-existent
