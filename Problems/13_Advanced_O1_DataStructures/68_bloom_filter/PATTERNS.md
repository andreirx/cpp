# Bloom Filter - Patterns

## Pattern Category
**Probabilistic Data Structure**: Trade accuracy for space efficiency

---

## Recognition Triggers

| Trigger | Why Bloom Filter |
|---------|------------------|
| "Check if definitely NOT in set" | No false negatives property |
| "Space-efficient membership test" | Much smaller than hash set |
| "False positives acceptable" | Probabilistic nature |
| "Large dataset, frequent queries" | Space-time tradeoff |
| "Avoid expensive lookup" | Pre-filter before real check |

---

## The Architecture

```
┌───────────────────────────────────────────────────────────┐
│                      Bloom Filter                         │
├───────────────────────────────────────────────────────────┤
│  Bit array (m bits): [0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,0]    │
│                          ↑   ↑   ↑       ↑   ↑            │
│                       positions set by inserted items     │
│                                                           │
│  k hash functions: h1, h2, h3                             │
├───────────────────────────────────────────────────────────┤
│  add("cat"):                                              │
│    h1("cat")%m=2, h2("cat")%m=4, h3("cat")%m=6            │
│    Set bits 2, 4, 6                                       │
│                                                           │
│  contains("cat"):                                         │
│    Check bits 2, 4, 6 → all 1 → possibly present          │
│                                                           │
│  contains("dog"):                                         │
│    h1("dog")%m=1, h2("dog")%m=4, h3("dog")%m=9            │
│    Bit 1 is 0 → definitely NOT present                   │
└───────────────────────────────────────────────────────────┘
```

---

## Algorithm: Add

```cpp
void add(const std::string& item) {
    for (int i = 0; i < numHashes; i++) {
        size_t hash = computeHash(item, i);
        size_t index = hash % size;
        bits[index] = true;
    }
}
```

---

## Algorithm: Contains

```cpp
bool contains(const std::string& item) {
    for (int i = 0; i < numHashes; i++) {
        size_t hash = computeHash(item, i);
        size_t index = hash % size;
        if (!bits[index]) {
            return false;  // Definitely NOT in set
        }
    }
    return true;  // Possibly in set (might be false positive)
}
```

---

## Hash Function Implementation

Using **double hashing** to generate k hashes from 2 base hashes:

```cpp
size_t computeHash(const std::string& item, int i) {
    // Base hashes
    size_t h1 = std::hash<std::string>{}(item);
    size_t h2 = std::hash<std::string>{}(item + "salt");

    // Combined hash for index i
    return h1 + i * h2;
}
```

Alternative: Use different seed values with same hash function.

---

## C++11 Implementation

```cpp
#include <vector>
#include <string>
#include <functional>

class BloomFilter {
    std::vector<bool> bits;
    int numHashes;
    size_t size;

public:
    BloomFilter(size_t size, int numHashes)
        : bits(size, false), numHashes(numHashes), size(size) {}

    void add(const std::string& item) {
        for (int i = 0; i < numHashes; i++) {
            bits[hash(item, i) % size] = true;
        }
    }

    bool contains(const std::string& item) const {
        for (int i = 0; i < numHashes; i++) {
            if (!bits[hash(item, i) % size]) {
                return false;
            }
        }
        return true;
    }

private:
    size_t hash(const std::string& item, int i) const {
        size_t h1 = std::hash<std::string>{}(item);
        size_t h2 = std::hash<std::string>{}(item + std::to_string(i));
        return h1 + i * h2;
    }
};
```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| add | O(k) | O(1) |
| contains | O(k) | O(1) |
| Total space | - | O(m) bits |

Where k = number of hash functions, m = bit array size

Compare to HashSet: O(n) space for n elements

---

## Choosing Parameters

### Rules of Thumb
```
m = -n * ln(p) / (ln(2))^2

For 1% false positive rate:
  m ≈ 10n bits (10 bits per element)

For 0.1% false positive rate:
  m ≈ 15n bits

Optimal k ≈ 0.7 * (m/n)
```

### Example
```
n = 1,000,000 elements
p = 1% false positive rate

m = 1,000,000 * 10 = 10,000,000 bits ≈ 1.2 MB
k = 7 hash functions

Compare to HashSet storing strings:
  Average 20 bytes per string = 20 MB
  Bloom filter is ~17x smaller!
```

---

## Interview Discussion Points

1. **When to use Bloom Filter vs Hash Set?**
   - Use Bloom when space is critical and false positives OK
   - Use HashSet when you need exact membership

2. **What about deletions?**
   - Standard Bloom can't delete (bit might be shared)
   - Counting Bloom Filter uses counters instead of bits

3. **How to reduce false positives?**
   - Increase bit array size
   - Increase hash functions (to a point)
   - Or: Use quotient filter, cuckoo filter

4. **Hash function quality?**
   - Must be uniform and independent
   - MurmurHash, xxHash are good choices

---

## Variations

### Counting Bloom Filter
```cpp
// Use counters instead of bits
std::vector<uint8_t> counts;

void add(item) {
    for each hash position: counts[pos]++;
}

void remove(item) {
    for each hash position: counts[pos]--;
}

bool contains(item) {
    return all counts[pos] > 0;
}
```

### Scalable Bloom Filter
```cpp
// Grow by adding new filters
std::vector<BloomFilter> filters;

void add(item) {
    if (currentFilter.isFull()) {
        filters.push_back(newFilter);
    }
    currentFilter.add(item);
}

bool contains(item) {
    return any filter.contains(item);
}
```

---

## Related Problems

- Design a Spam Filter (classic application)
- Check if Username Exists (pre-filter)
- Web Crawler URL Deduplication
