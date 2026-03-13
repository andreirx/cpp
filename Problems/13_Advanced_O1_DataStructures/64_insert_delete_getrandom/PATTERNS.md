# Insert Delete GetRandom O(1) - Patterns

## Pattern Category
**Swap-and-Pop Idiom**: Maintain array order invariant while enabling O(1) deletion

---

## Recognition Triggers

| Trigger | Why This Pattern |
|---------|------------------|
| "O(1) insert, delete, AND random" | Need combined structure |
| "Equal probability random selection" | Need contiguous array |
| "Set operations with random access" | HashMap + Vector |

---

## The Architecture

```
┌─────────────────────────────────────────┐
│           RandomizedSet                 │
├─────────────────────────────────────────┤
│  nums: [5, 3, 8, 1]                     │
│         ↑  ↑  ↑  ↑                      │
│         0  1  2  3  (indices)           │
│                                         │
│  valToIndex: {5→0, 3→1, 8→2, 1→3}       │
└─────────────────────────────────────────┘
```

---

## The Swap-and-Pop Idiom

```cpp
bool remove(int val) {
    if (!valToIndex.count(val)) return false;

    // Step 1: Find positions
    int idxToRemove = valToIndex[val];
    int lastVal = nums.back();

    // Step 2: Swap last element into the hole
    nums[idxToRemove] = lastVal;
    valToIndex[lastVal] = idxToRemove;

    // Step 3: Remove last element
    nums.pop_back();
    valToIndex.erase(val);

    return true;
}
```

### Visual Walkthrough
```
remove(3) from [5, 3, 8, 1]:

Initial:
  nums: [5, 3, 8, 1]
  map:  {5→0, 3→1, 8→2, 1→3}

After swap (1 into position 1):
  nums: [5, 1, 8, 1]  ← temporary duplicate
  map:  {5→0, 3→1, 8→2, 1→1}  ← update 1's index

After pop_back:
  nums: [5, 1, 8]
  map:  {5→0, 1→1, 8→2}  ← erase 3

Result: [5, 1, 8] - all operations O(1)
```

---

## Why Each Component

| Component | Structure | Purpose |
|-----------|-----------|---------|
| **nums** | `vector<int>` | O(1) random index access |
| **valToIndex** | `unordered_map<int,int>` | O(1) find index of value |
| **rand()** | Standard library | Uniform random index |

---

## C++11 Implementation Notes

```cpp
#include <vector>
#include <unordered_map>
#include <cstdlib>  // rand()

class RandomizedSet {
    std::vector<int> nums;
    std::unordered_map<int, int> valToIndex;

public:
    bool insert(int val) {
        if (valToIndex.count(val)) return false;
        nums.push_back(val);
        valToIndex[val] = nums.size() - 1;
        return true;
    }

    bool remove(int val) {
        if (!valToIndex.count(val)) return false;

        int idx = valToIndex[val];
        int lastVal = nums.back();

        nums[idx] = lastVal;
        valToIndex[lastVal] = idx;

        nums.pop_back();
        valToIndex.erase(val);

        return true;
    }

    int getRandom() {
        return nums[rand() % nums.size()];
    }
};
```

---

## Edge Cases

1. **Remove last element**: Works correctly (swap with itself)
2. **Single element**: Remove leaves empty set
3. **Insert duplicate**: Return false, no modification
4. **Remove non-existent**: Return false, no modification

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| insert | O(1) avg | O(n) total |
| remove | O(1) avg | - |
| getRandom | O(1) | - |

---

## Interview Discussion Points

1. **Why not just use unordered_set?**
   - No O(1) random access to elements
   - Would need to iterate (O(n)) or maintain separate index

2. **Why vector, not list?**
   - List has O(1) delete with iterator, but O(n) random access
   - Vector has O(n) delete, but swap-and-pop makes it O(1)

3. **What about thread safety?**
   - Current implementation not thread-safe
   - Would need locks or lock-free structures

4. **Better random?**
   - `rand()` has issues; `std::mt19937` is better
   - For interview, `rand()` is acceptable

---

## Variants

### With Duplicates
```cpp
// Map becomes value → set of indices
std::unordered_map<int, std::unordered_set<int>> indices;

// Remove picks any one index from the set
```

### With Weighted Random
```cpp
// Store {value, weight} pairs
// Use cumulative weights and binary search
```

---

## Related Problems

- LRU Cache (also uses HashMap + structure)
- Design Twitter (random/chronological access)
- Shuffle an Array (random access pattern)
