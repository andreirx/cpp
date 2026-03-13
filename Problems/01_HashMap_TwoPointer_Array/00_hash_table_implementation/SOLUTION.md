# Hash Table Implementation - Solution

## The Core Insight

A hash table is an **array with smart indexing**. Instead of searching for a key, we compute its position directly using a hash function. Collisions are inevitable; the art is handling them efficiently.

## Approach 1: Separate Chaining

### Why Chaining?

Each bucket holds a list of entries. Collisions just add to the list. Simple, robust, and easy to implement correctly.

### Data Structure

```cpp
struct HashTable {
    vector<list<pair<int,int>>> buckets;
    int size;      // Number of elements
    int capacity;  // Number of buckets
};
```

### Hash Function

```cpp
int hash(int key) {
    return ((key % capacity) + capacity) % capacity;
    // Double mod handles negative keys
}
```

### Put Operation

```cpp
void put(int key, int value) {
    int idx = hash(key);

    // Check if key exists, update if so
    for (auto& [k, v] : buckets[idx]) {
        if (k == key) {
            v = value;
            return;
        }
    }

    // Key not found, insert new entry
    buckets[idx].push_back({key, value});
    size++;

    // Resize if load factor > 0.75
    if ((double)size / capacity > 0.75) {
        resize();
    }
}
```

### Get Operation

```cpp
int get(int key) {
    int idx = hash(key);

    for (auto& [k, v] : buckets[idx]) {
        if (k == key) return v;
    }

    return -1;  // Not found
}
```

### Remove Operation

```cpp
void remove(int key) {
    int idx = hash(key);

    auto& bucket = buckets[idx];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->first == key) {
            bucket.erase(it);
            size--;
            return;
        }
    }
}
```

## Approach 2: Open Addressing (Linear Probing)

### Why Open Addressing?

No extra pointers, cache-friendly memory layout. Better performance when load factor is kept low.

### Data Structure

```cpp
struct Entry {
    int key, value;
    bool occupied = false;
    bool deleted = false;  // Tombstone for lazy deletion
};

vector<Entry> table;
```

### Put Operation

```cpp
void put(int key, int value) {
    int idx = hash(key);
    int start = idx;

    // Find slot: either empty, deleted, or same key
    while (table[idx].occupied && !table[idx].deleted && table[idx].key != key) {
        idx = (idx + 1) % capacity;
        if (idx == start) {
            resize();  // Table full
            put(key, value);
            return;
        }
    }

    if (!table[idx].occupied || table[idx].deleted) size++;
    table[idx] = {key, value, true, false};
}
```

### Get Operation

```cpp
int get(int key) {
    int idx = hash(key);
    int start = idx;

    while (table[idx].occupied || table[idx].deleted) {
        if (table[idx].occupied && !table[idx].deleted && table[idx].key == key) {
            return table[idx].value;
        }
        idx = (idx + 1) % capacity;
        if (idx == start) break;
    }

    return -1;
}
```

### Remove Operation

```cpp
void remove(int key) {
    int idx = hash(key);
    int start = idx;

    while (table[idx].occupied || table[idx].deleted) {
        if (table[idx].occupied && !table[idx].deleted && table[idx].key == key) {
            table[idx].deleted = true;  // Mark as tombstone
            size--;
            return;
        }
        idx = (idx + 1) % capacity;
        if (idx == start) break;
    }
}
```

## Complexity Analysis

### Average Case (Good Hash Function, Low Load Factor)

| Operation | Time |
|-----------|------|
| put | O(1) |
| get | O(1) |
| remove | O(1) |

### Worst Case (All Keys Collide)

| Operation | Chaining | Open Addressing |
|-----------|----------|-----------------|
| put | O(n) | O(n) |
| get | O(n) | O(n) |
| remove | O(n) | O(n) |

### Space

O(n + m) where n = elements, m = buckets

## Resizing (Rehashing)

```cpp
void resize() {
    int oldCapacity = capacity;
    capacity *= 2;
    vector<list<pair<int,int>>> oldBuckets = std::move(buckets);
    buckets.assign(capacity, {});
    size = 0;

    for (auto& bucket : oldBuckets) {
        for (auto& [key, value] : bucket) {
            put(key, value);  // Re-insert with new hash
        }
    }
}
```

## Walkthrough Example

```
HashTable with capacity=5

put(1, 10):
  hash(1) = 1
  buckets[1] = [(1,10)]

put(6, 60):
  hash(6) = 1 (collision!)
  buckets[1] = [(1,10), (6,60)]

put(2, 20):
  hash(2) = 2
  buckets[2] = [(2,20)]

State:
  [0]: []
  [1]: [(1,10), (6,60)]
  [2]: [(2,20)]
  [3]: []
  [4]: []

get(6):
  hash(6) = 1
  Search bucket[1]: skip (1,10), find (6,60)
  Return 60

remove(1):
  hash(1) = 1
  Find (1,10) in bucket[1], remove it
  buckets[1] = [(6,60)]
```

## Why Tombstones in Open Addressing?

Without tombstones:
```
put(1, 10)  → slot 1
put(6, 60)  → slot 1 taken, probe to slot 2
remove(1)   → slot 1 now empty
get(6)      → hash(6)=1, slot 1 empty, STOP → not found (WRONG!)
```

With tombstones:
```
remove(1)   → slot 1 marked DELETED (tombstone)
get(6)      → hash(6)=1, slot 1 deleted, CONTINUE probing
            → slot 2 has (6,60) → found!
```

## Edge Cases

1. **Empty table**: get/remove return -1 or no-op
2. **Update existing key**: put overwrites value
3. **Remove non-existent**: No-op
4. **Many deletions**: May need periodic rehash to remove tombstones
5. **Negative keys**: Handle in hash function
