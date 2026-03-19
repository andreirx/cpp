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
}
```

**Why the double modulo:** In C++ (and C), the `%` operator preserves the
sign of the dividend. For negative keys:

```
key = -7, capacity = 5
-7 % 5 = -2   (C++ result, NOT the mathematical 3)
```

Mathematical modulo always returns a non-negative result: `-7 mod 5 = 3`.
C++ returns `-2` because `-7 = (-1) × 5 + (-2)`, and C++ defines
`(a/b)*b + a%b == a`, with integer division truncating toward zero.

The fix `((key % capacity) + capacity) % capacity`:
```
((-7 % 5) + 5) % 5 = (-2 + 5) % 5 = 3 % 5 = 3
```

Adding `capacity` shifts a negative remainder into the positive range.
The second `%` handles the case where the result of `key % capacity` was
already non-negative (e.g., `(2 + 5) % 5 = 7 % 5 = 2`, unchanged).

This is a C/C++ specific hazard. Python's `%` always returns a
non-negative result, so `hash(key) = key % capacity` works directly.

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

## Load Factor and Why 0.75

The **load factor** α = size / capacity (number of stored elements divided
by number of buckets). It directly determines expected performance.

**For separate chaining:** The expected chain length equals α. At α = 0.75,
the average lookup traverses 0.75 nodes per bucket. At α = 2.0, chains
average 2 nodes — still O(1) but with 2.67x more comparisons. Chaining
degrades gracefully; even high load factors only increase the constant.

**For open addressing:** The expected number of probes for a successful
search is approximately `(1/α) × ln(1/(1-α))` (uniform probing), and for
an unsuccessful search approximately `1/(1-α)`:

```
α = 0.50 → ~1.4 probes (successful), 2.0 probes (miss)
α = 0.75 → ~1.8 probes (successful), 4.0 probes (miss)
α = 0.90 → ~2.6 probes (successful), 10.0 probes (miss)
α = 0.99 → ~4.7 probes (successful), 100.0 probes (miss)
```

Open addressing degrades rapidly as α approaches 1.0 because every
insertion must find an empty slot, and near-full tables have few.

**Why 0.75:** It balances space efficiency (75% of allocated memory is
used) against collision rate (chains average < 1 node for chaining, ~4
probes for open addressing misses). Java's `HashMap` uses this threshold.
Some implementations use 0.5 for open addressing (more probe-sensitive)
or 1.0 for chaining (more collision-tolerant).

**Why resize to 2×:** Doubling capacity halves the load factor. Since
resizing copies all n elements (O(n) work), amortized over the n
insertions that caused the resize, each insertion pays O(1) amortized
cost — the same argument as `std::vector` doubling.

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
