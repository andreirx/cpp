# Bloom Filter - Solution

## The Core Insight

**Probabilistic Set Membership**: Trade exactness for space efficiency. May have false positives, never false negatives.

## Data Structure Design

```cpp
vector<bool> bits;  // Bit array of size m
int numHashes;      // Number of hash functions k
```

## Operations

### Add(item)
```
For i from 1 to k:
  index = hash_i(item) % m
  bits[index] = true
```

### MightContain(item)
```
For i from 1 to k:
  index = hash_i(item) % m
  If bits[index] == false:
    return false  // Definitely not in set
return true  // Probably in set (might be false positive)
```

## Complexity Analysis

**Add: O(k)**

**MightContain: O(k)**

**Space: O(m)** bits (much smaller than storing actual elements)

## Optimal Parameters

Given n expected elements and desired false positive rate p:
- m (bits) = -n × ln(p) / (ln(2))²
- k (hashes) = (m/n) × ln(2)

For p = 1% (0.01):
- m ≈ 9.6n bits (about 1.2 bytes per element)
- k ≈ 7

### Why These Formulas Are Correct

**Step 1: Probability a single bit is still 0.**

Each hash function sets one random bit. After inserting one element with k hash
functions, the probability a specific bit was NOT set by any single hash is:

```
P(bit not set by one hash) = 1 - 1/m
```

After inserting n elements (kn total hash operations):

```
P(bit still 0) = (1 - 1/m)^(kn)
```

Using the approximation (1 - 1/m)^m ≈ e^(-1) for large m:

```
P(bit still 0) ≈ e^(-kn/m)
```

**Step 2: False positive probability.**

A false positive occurs when a non-member hashes to k positions that are ALL set
(by coincidence, from other elements). Each of its k hash positions is set with
probability (1 - e^(-kn/m)), so:

```
p_fp = (1 - e^(-kn/m))^k
```

**Step 3: Optimal k (number of hash functions).**

Minimize p_fp with respect to k. Let f = e^(-kn/m) (fraction of zero bits).

Taking ln of both sides of p_fp and differentiating with respect to k, the minimum
occurs when f = 1/2 — exactly half the bits are set. Solving:

```
e^(-kn/m) = 1/2
-kn/m = ln(1/2)
k = (m/n) × ln(2)
```

**Step 4: Solving for m given target false positive rate p.**

Substitute optimal k back into the false positive formula. At the optimum,
p_fp = (1/2)^k, so:

```
p = (1/2)^k = (1/2)^((m/n) ln 2)
ln(p) = -(m/n)(ln 2)^2
m = -n × ln(p) / (ln 2)^2
```

**Concrete example:** For n = 1,000,000 elements and p = 1% (0.01):
- m = -1,000,000 × ln(0.01) / (ln 2)^2 = -1,000,000 × (-4.605) / 0.480 ≈ 9,585,058 bits ≈ 1.14 MB
- k = (9.585) × 0.693 ≈ 6.64, rounded to 7
- Compare: storing 1 million strings would require ~50 MB in a hash set

## Hash Functions

Use double hashing to generate k hash values from 2:

```cpp
hash_i(item) = (hash1(item) + i × hash2(item)) % m
```

### Why Two Hash Functions Suffice for k

Naively, k hash functions means k independent hash implementations. Kirsch and
Mitzenmacher (2006) proved that the linear combination `h1(x) + i × h2(x)` for
i = 0, 1, ..., k-1 achieves the **same asymptotic false positive rate** as k
fully independent hash functions.

**Intuition:** What matters for the false positive rate is how many bits are set
in total, not the correlation between hash positions for a single element. The
linear combination produces positions that are sufficiently spread across the bit
array. As long as the two base hash functions are independent and uniform, the
derived positions behave "independently enough" for the probability analysis to hold.

**The practical consequence:** Instead of implementing 7 different hash functions
(which is error-prone and slow), compute just two hashes per element and derive
all 7 positions arithmetically. This costs 2 hash computations + 5 additions and
multiplications, versus 7 full hash computations.

## C++ Implementation

```cpp
class BloomFilter {
    vector<bool> bits;
    int m, k;

    size_t hash1(const string& s) {
        return std::hash<string>{}(s);
    }

    size_t hash2(const string& s) {
        size_t h = 0;
        for (char c : s) {
            h = h * 31 + c;
        }
        return h;
    }

public:
    BloomFilter(int expectedItems, double falsePositiveRate) {
        m = -(expectedItems * log(falsePositiveRate)) / (log(2) * log(2));
        k = (m / expectedItems) * log(2);
        bits.resize(m, false);
    }

    void add(const string& item) {
        size_t h1 = hash1(item);
        size_t h2 = hash2(item);
        for (int i = 0; i < k; i++) {
            bits[(h1 + i * h2) % m] = true;
        }
    }

    bool mightContain(const string& item) {
        size_t h1 = hash1(item);
        size_t h2 = hash2(item);
        for (int i = 0; i < k; i++) {
            if (!bits[(h1 + i * h2) % m]) return false;
        }
        return true;
    }
};
```

## Why False Positives Occur

Item X sets bits at positions {2, 5, 9}
Item Y sets bits at positions {5, 7, 11}
Query Z hashes to positions {2, 7, 11}

All of Z's positions are set (by X and Y combined), but Z was never added.

## Why No False Negatives

If item was added, all its hash positions are set.
If mightContain returns false, at least one position is unset.
Therefore, item was definitely not added.

## Applications

- Database query optimization (check if record might exist before disk access)
- Web caching (check if URL might be cached)
- Spam filtering (check if email might be spam)
- Network routing (check if packet might be duplicate)

## Limitations

1. **Cannot delete**: Setting bit to 0 might break other items
2. **False positives**: Must tolerate or verify positives
3. **Cannot enumerate**: Can't list stored items
4. **Size is fixed**: Must estimate n upfront

## Variant: Counting Bloom Filter

Use counters instead of bits to support deletion:
```cpp
vector<int> counters;  // Instead of vector<bool>

void add(item): counters[hash(item)]++
void remove(item): counters[hash(item)]--
bool mightContain(item): return counters[hash(item)] > 0
```

More space (8× for int vs bool) but supports removal.

---

# TECH LEAD ESCALATION

## The Interview Trap: vector<bool> Specialization

**vector<bool> is NOT a container of bools:**

```cpp
vector<bool> bits(1000);
bits[0] = true;

bool* ptr = &bits[0];  // COMPILE ERROR!
// vector<bool> stores bits packed, not individual bools
```

**Under the hood:**
- `vector<bool>` packs 8 bits per byte
- `bits[i]` returns a proxy object, not a reference
- Cannot take address of individual bits
- Not thread-safe for concurrent bit access

**Production alternatives:**

```cpp
// Option 1: vector<char> (1 byte per bit, but simple)
vector<char> bits(1000);

// Option 2: bitset (compile-time size)
bitset<1000> bits;

// Option 3: Custom bit vector with word-level atomics
class AtomicBitVector {
    vector<atomic<uint64_t>> words;

    void set(size_t i) {
        size_t word = i / 64;
        size_t bit = i % 64;
        words[word].fetch_or(1ULL << bit, memory_order_relaxed);
    }
};
```

## Memory Layout: Cache Line Considerations

**Problem: Random hash positions cause cache misses**

```cpp
void add(const string& item) {
    for (int i = 0; i < k; i++) {
        size_t idx = (h1 + i * h2) % m;
        bits[idx] = true;  // Random access across entire array
    }
}
// With m = 10MB, each hash likely hits different cache line
// k = 7 hashes = potentially 7 cache misses
```

**Production optimization: Block-based Bloom filter**

```cpp
class BlockedBloomFilter {
    static const int BLOCK_SIZE = 512;  // Fits in cache line
    vector<bitset<BLOCK_SIZE>> blocks;

    void add(const string& item) {
        size_t blockIdx = hash1(item) % blocks.size();
        // All k bits set within ONE block (one cache line)
        for (int i = 0; i < k; i++) {
            size_t bitIdx = (hash2(item) + i * hash3(item)) % BLOCK_SIZE;
            blocks[blockIdx][bitIdx] = true;
        }
    }
};
```

**Trade-off:** Slightly higher false positive rate, but much better cache behavior.

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentBloomFilter {
    std::mutex mtx;
    BloomFilter bf;

    void add(const string& item) {
        std::lock_guard<std::mutex> lock(mtx);
        bf.add(item);
    }
};
```

### Level 2: Reader-Writer Lock
```cpp
class ConcurrentBloomFilter {
    std::shared_mutex mtx;

    void add(const string& item) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        bf.add(item);  // Write
    }

    bool mightContain(const string& item) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return bf.mightContain(item);  // Read-only
    }
};
```

### Level 3: Lock-Free (Atomic Bits)
```cpp
class LockFreeBloomFilter {
    vector<atomic<uint64_t>> words;

    void add(const string& item) {
        for (int i = 0; i < k; i++) {
            size_t idx = (h1 + i * h2) % totalBits;
            size_t word = idx / 64;
            size_t bit = idx % 64;
            words[word].fetch_or(1ULL << bit, memory_order_relaxed);
        }
    }

    bool mightContain(const string& item) {
        for (int i = 0; i < k; i++) {
            size_t idx = (h1 + i * h2) % totalBits;
            size_t word = idx / 64;
            size_t bit = idx % 64;
            if (!(words[word].load(memory_order_relaxed) & (1ULL << bit))) {
                return false;
            }
        }
        return true;
    }
};
```

**Why memory_order_relaxed?**
- Bloom filter tolerates races: concurrent add/query may miss the add
- This is acceptable because false negatives never occur (bit once set stays set)
- No ordering guarantees needed between independent bits

## Interview Discussion Points

**Q: "How to resize a Bloom filter?"**

Cannot resize efficiently. Options:
1. **Scalable Bloom Filter:** Chain of filters, each 2× previous size
2. **Rebuild:** Create new filter, re-add all elements (need to track elements separately)
3. **Over-provision:** Estimate max size upfront

**Q: "How to merge two Bloom filters?"**

If same size and hash functions:
```cpp
void merge(const BloomFilter& other) {
    for (size_t i = 0; i < bits.size(); i++) {
        bits[i] = bits[i] | other.bits[i];  // OR the bit vectors
    }
}
```

**Q: "How to estimate current element count?"**

```cpp
double estimateCount() {
    int setBits = 0;
    for (bool b : bits) if (b) setBits++;

    // n ≈ -(m/k) × ln(1 - setBits/m)
    double ratio = (double)setBits / m;
    return -(double)m / k * log(1 - ratio);
}
```

**Q: "Bloom filter vs Cuckoo filter?"**

| Aspect | Bloom Filter | Cuckoo Filter |
|--------|-------------|---------------|
| Deletion | Not supported | Supported |
| False positive rate | ~1% typical | Similar |
| Space | 10 bits/element | 12 bits/element |
| Lookup | k hash probes | 2 hash probes |
| Insert | Always succeeds | May fail (rare) |

Cuckoo filter is better when deletion is needed.
