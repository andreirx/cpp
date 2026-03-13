# Hash Table Implementation

## Problem Statement

Design and implement a hash table (hash map) from scratch that supports:

- **put(key, value)**: Insert or update a key-value pair
- **get(key)**: Return the value for key, or -1 if not found
- **remove(key)**: Remove the key-value pair if it exists

Implement without using any built-in hash table libraries.

## Constraints

- 0 <= key, value <= 10^6
- At most 10^4 operations
- Keys are integers (for simplicity)

## Examples

### Example 1
```
put(1, 1)
put(2, 2)
get(1)      → 1
get(3)      → -1 (not found)
put(2, 1)   → update value
get(2)      → 1
remove(2)
get(2)      → -1
```

### Example 2
```
put(1000000, 999)
get(1000000)  → 999
put(1, 1)
put(10001, 2)  → may collide with 1 depending on table size
get(1)        → 1
get(10001)    → 2
```

## Key Concepts to Implement

### 1. Hash Function
Convert key to array index. Must be:
- Deterministic: same key → same index
- Uniform: spread keys evenly across buckets
- Fast: O(1) computation

### 2. Collision Resolution
Handle multiple keys mapping to same index:
- **Chaining**: Each bucket is a linked list
- **Open Addressing**: Probe for next empty slot
  - Linear probing: check i, i+1, i+2, ...
  - Quadratic probing: check i, i+1², i+2², ...
  - Double hashing: check i, i+h2(k), i+2*h2(k), ...

### 3. Load Factor and Resizing
- Load factor = n/m (elements / buckets)
- High load factor → more collisions
- Resize (rehash) when load factor exceeds threshold

## Complexity Goals

| Operation | Average | Worst Case |
|-----------|---------|------------|
| put | O(1) | O(n) |
| get | O(1) | O(n) |
| remove | O(1) | O(n) |

Worst case occurs with many collisions (poor hash function or adversarial input).

## What to Demonstrate

1. **Hash function design**: Show how keys map to indices
2. **Collision handling**: Show chain or probe sequence
3. **State visualization**: Print bucket contents after each operation
4. **Optional**: Implement resizing when load factor exceeds threshold

## Follow-up Questions

1. How would you handle string keys?
2. What if keys could be any object?
3. How do real implementations achieve O(1) amortized?
4. What's the difference between HashMap and HashSet?
5. How does C++ `std::unordered_map` work internally?
