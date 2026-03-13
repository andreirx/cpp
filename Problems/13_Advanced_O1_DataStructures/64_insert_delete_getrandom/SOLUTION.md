# Insert Delete GetRandom O(1) - Solution

## The Core Insight

**HashMap + Vector + Swap-and-Pop idiom**

- HashMap: value → index for O(1) lookup/delete
- Vector: values for O(1) random access
- Swap-and-Pop: O(1) deletion from vector

## Data Structure Design

```cpp
vector<int> vals;
unordered_map<int, int> valToIdx;  // value → index in vals
```

## Operations

### Insert(val)
```
If val in map: return false
vals.push_back(val)
valToIdx[val] = vals.size() - 1
return true
```

### Remove(val)
```
If val not in map: return false
idx = valToIdx[val]
lastVal = vals.back()

// Swap with last element
vals[idx] = lastVal
valToIdx[lastVal] = idx

// Remove last element
vals.pop_back()
valToIdx.erase(val)
return true
```

### GetRandom()
```
return vals[rand() % vals.size()]
```

## Why Swap-and-Pop?

Removing from middle of vector is O(n). But if we swap with last element first, then pop_back is O(1).

```
vals = [5, 3, 8, 1]
Remove 3:
  Swap 3 and 1: [5, 1, 8, 3]
  Pop: [5, 1, 8]
  Update map: valToIdx[1] = 1
```

## Complexity Analysis

**All operations: O(1) average**

**Space: O(n)**

## C++ Implementation

```cpp
class RandomizedSet {
    vector<int> vals;
    unordered_map<int, int> valToIdx;

public:
    bool insert(int val) {
        if (valToIdx.count(val)) return false;
        valToIdx[val] = vals.size();
        vals.push_back(val);
        return true;
    }

    bool remove(int val) {
        if (!valToIdx.count(val)) return false;

        int idx = valToIdx[val];
        int lastVal = vals.back();

        vals[idx] = lastVal;
        valToIdx[lastVal] = idx;

        vals.pop_back();
        valToIdx.erase(val);
        return true;
    }

    int getRandom() {
        return vals[rand() % vals.size()];
    }
};
```

## Edge Cases

1. **Remove when size = 1**: Works (swap with self, then remove)
2. **Remove element at end**: Works (swap with self)
3. **Insert duplicate**: Return false
4. **Remove non-existent**: Return false

## Variant: Allow Duplicates

Use `unordered_map<int, unordered_set<int>>` to store multiple indices:

```cpp
unordered_map<int, unordered_set<int>> valToIndices;

// Insert: always succeeds, add index to set
// Remove: remove one index from set
// If set becomes empty, erase from map
```

## Why This Pattern is Important

The swap-and-pop idiom enables O(1) operations on dynamic collections. Used in:
- Game engines (entity management)
- Database record management
- Connection pools

---

# TECH LEAD ESCALATION

## The Interview Trap: Duplicate Handling

**"What if we allow duplicates?"**

The naive extension breaks:
```cpp
unordered_map<int, int> valToIdx;  // Can't store multiple indices for same value
```

**Correct approach: Map value to SET of indices**

```cpp
class RandomizedCollection {
    vector<int> nums;
    unordered_map<int, unordered_set<int>> valToIndices;

public:
    bool insert(int val) {
        nums.push_back(val);
        valToIndices[val].insert(nums.size() - 1);
        // Return true only if this was the first occurrence
        return valToIndices[val].size() == 1;
    }

    bool remove(int val) {
        if (valToIndices.find(val) == valToIndices.end() ||
            valToIndices[val].empty()) {
            return false;
        }

        // Get ANY index where val appears
        int idxToRemove = *valToIndices[val].begin();
        int lastVal = nums.back();
        int lastIdx = nums.size() - 1;

        // Swap with last element
        nums[idxToRemove] = lastVal;

        // Update index sets
        valToIndices[val].erase(idxToRemove);
        valToIndices[lastVal].erase(lastIdx);
        if (idxToRemove != lastIdx) {
            valToIndices[lastVal].insert(idxToRemove);
        }

        // Clean up
        nums.pop_back();
        if (valToIndices[val].empty()) {
            valToIndices.erase(val);
        }
        return true;
    }

    int getRandom() {
        return nums[rand() % nums.size()];
    }
};
```

**The subtle bug:** When removing, if `val == lastVal` (removing the last element), we must NOT insert `idxToRemove` back into the set. The check `if (idxToRemove != lastIdx)` handles this.

## The Interview Trap: Random Distribution Bias

**Problem with `rand() % n`:**

```cpp
// Assume RAND_MAX = 32767, n = 10000
// rand() returns 0..32767, we want 0..9999
// Indices 0..2767 appear 4 times (0, 10000, 20000, 30000 map to 0..2767)
// Indices 2768..9999 appear 3 times
// Bias: 4/3 = 33% more likely for indices 0..2767
```

**Correct approach: Rejection sampling**

```cpp
int getRandom() {
    int n = nums.size();
    int buckets = (RAND_MAX + 1) / n;
    int limit = buckets * n;

    int r;
    do {
        r = rand();
    } while (r >= limit);  // Reject biased samples

    return nums[r % n];
}
```

**C++11 proper approach: `<random>` library**

```cpp
#include <random>

class RandomizedSet {
    std::vector<int> nums;
    std::unordered_map<int, int> valToIdx;
    std::mt19937 rng{std::random_device{}()};  // Mersenne Twister

public:
    int getRandom() {
        std::uniform_int_distribution<int> dist(0, nums.size() - 1);
        return nums[dist(rng)];
    }
};
```

Why Mersenne Twister:
- Period: 2^19937 - 1 (vs ~32768 for rand())
- 623-dimensional equidistribution (statistically high quality)
- State: 624 × 32 bits (not just one 32-bit seed)

## Memory Layout: Vector Capacity Management

**Problem: Vector resizing**

```cpp
vector<int> nums;
nums.push_back(1);  // Capacity: 1 → 2
nums.push_back(2);  // Capacity: 2 → 4
nums.push_back(3);
nums.push_back(4);
nums.push_back(5);  // Capacity: 4 → 8

// Every resize: O(n) copy + reallocation
// Total for n inserts: O(n) amortized, but with memory spikes
```

**Production optimization: Reserve capacity**

```cpp
RandomizedSet(int expectedSize) {
    nums.reserve(expectedSize);
    // Single allocation, no resize spikes
}
```

**Memory fragmentation concern:**
After many insert/remove cycles:
- Vector has allocated capacity, say 1000 elements
- Only 10 elements remain
- Memory is wasted

**Solution: Shrink threshold**
```cpp
void remove(int val) {
    // ... swap and pop ...

    // Shrink if usage drops below 25%
    if (nums.size() < nums.capacity() / 4) {
        nums.shrink_to_fit();  // C++11
    }
}
```

Tradeoff: shrink_to_fit() may cause reallocation. Use only if memory is constrained.

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentRandomizedSet {
    std::mutex mtx;
    RandomizedSet rs;

    bool insert(int val) {
        std::lock_guard<std::mutex> lock(mtx);
        return rs.insert(val);
    }
    // ... same for remove, getRandom
};
```

### Level 2: Reader-Writer Lock - PARTIALLY HELPS

Unlike LRU/LFU, getRandom() is truly read-only:
```cpp
class ConcurrentRandomizedSet {
    std::shared_mutex mtx;  // C++17

    bool insert(int val) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        return rs.insert(val);
    }

    int getRandom() {
        std::shared_lock<std::shared_mutex> lock(mtx);  // Multiple readers OK
        return rs.getRandom();
    }
};
```

**Benefit:** If workload is 90% getRandom(), 10% insert/remove, this is a significant win.

### Level 3: Lock-Free (Partial)

getRandom can be made wait-free with atomics:
```cpp
class WaitFreeRandomRead {
    std::atomic<std::vector<int>*> current;
    std::mutex writeMtx;

    int getRandom() {
        std::vector<int>* snapshot = current.load(std::memory_order_acquire);
        // Safe to read from snapshot even if writes happen
        return (*snapshot)[rand() % snapshot->size()];
    }

    bool insert(int val) {
        std::lock_guard<std::mutex> lock(writeMtx);
        auto newVec = new std::vector<int>(*current.load());
        newVec->push_back(val);
        // Atomic swap - readers see old or new, never partial
        auto old = current.exchange(newVec, std::memory_order_release);
        // Must defer deletion (readers might still hold old pointer)
        // Use epoch-based reclamation or hazard pointers
    }
};
```

This is Copy-on-Write (COW): writes copy the entire structure. Only practical for read-heavy workloads.

## Interview Discussion Points

**Q: "What's the actual randomness of getRandom()?"**

Each element has equal probability 1/n if:
1. Vector indices are uniform random (addressed above)
2. No duplicate values (with duplicates, probability ∝ count)

**Q: "How would you implement weighted random?"**

Use prefix sums + binary search:
```cpp
class WeightedRandomizedSet {
    vector<int> values;
    vector<int> prefixSum;  // prefixSum[i] = sum of weights[0..i]

    int getRandom() {
        int totalWeight = prefixSum.back();
        int target = rand() % totalWeight;
        // Binary search for first prefix > target
        auto it = upper_bound(prefixSum.begin(), prefixSum.end(), target);
        return values[it - prefixSum.begin()];
    }
};
```

Now getRandom is O(log n), but insert/remove must update prefix sums (O(n) or O(log n) with segment tree).

**Q: "What if someone calls getRandom() on empty set?"**

Options:
1. Undefined behavior (current impl)
2. Throw exception
3. Return sentinel value
4. Use std::optional<int> (C++17)

```cpp
// C++11 approach: throw
int getRandom() {
    if (nums.empty()) throw std::out_of_range("Set is empty");
    return nums[rand() % nums.size()];
}
```
