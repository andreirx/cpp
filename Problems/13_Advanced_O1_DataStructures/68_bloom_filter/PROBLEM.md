# Bloom Filter

## Problem Statement

Design a **Bloom Filter**, a space-efficient probabilistic data structure that tests whether an element is a member of a set.

Implement the `BloomFilter` class:

- `BloomFilter(int size, int numHashes)` - Initialize with bit array size and number of hash functions
- `void add(string item)` - Add an item to the filter
- `bool contains(string item)` - Test if item might be in the set. Returns:
  - `true` if item is **possibly** in set (may have false positives)
  - `false` if item is **definitely not** in set (no false negatives)

---

## Properties

1. **No false negatives**: If `contains()` returns `false`, the item was never added
2. **Possible false positives**: If `contains()` returns `true`, the item *might* not have been added
3. **Space efficient**: Much smaller than storing actual elements
4. **No deletion**: Standard bloom filters don't support delete (see Counting Bloom Filter)

---

## Examples

### Example 1
```
BloomFilter bf(100, 3);   // 100 bits, 3 hash functions

bf.add("apple");
bf.add("banana");

bf.contains("apple");     // true (definitely added)
bf.contains("banana");    // true (definitely added)
bf.contains("cherry");    // false (definitely NOT added)
bf.contains("apricot");   // might be true (false positive) or false
```

---

## Key Insights

### How It Works
```
Bit array: [0,0,0,0,0,0,0,0,0,0]  (m = 10 bits)
Hash functions: h1, h2, h3        (k = 3)

add("cat"):
  h1("cat") % 10 = 2
  h2("cat") % 10 = 5
  h3("cat") % 10 = 8
  Set bits 2, 5, 8 to 1

Bit array: [0,0,1,0,0,1,0,0,1,0]

contains("cat"):
  Check bits 2, 5, 8 → all 1 → return true

contains("dog"):
  h1("dog") % 10 = 1
  h2("dog") % 10 = 5   ← happens to be 1 (from "cat")
  h3("dog") % 10 = 7
  Bit 7 is 0 → return false (definitely not present)

contains("xyz"):
  If all k bits happen to be 1 (from other insertions)
  → returns true (FALSE POSITIVE)
```

---

## Parameters and Math

### Optimal Parameters
Given expected number of elements `n` and desired false positive rate `p`:

- **Optimal bit array size**: `m = -n * ln(p) / (ln(2))^2`
- **Optimal hash functions**: `k = (m/n) * ln(2)`

### False Positive Probability
After inserting `n` elements:
```
P(false positive) ≈ (1 - e^(-kn/m))^k
```

---

## Multiple Hash Functions

Instead of k independent hash functions, use **double hashing**:
```
h_i(x) = h1(x) + i * h2(x)  for i = 0, 1, ..., k-1
```

This gives k hash values from just 2 hash functions.

---

## Why This Is Important

Bloom filters are used when:
1. Space is constrained
2. False positives are acceptable
3. False negatives are not acceptable
4. Set membership queries are frequent
