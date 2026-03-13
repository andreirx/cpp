# LFU Cache - Patterns

## Pattern Category
**Advanced Data Structure Composition**: HashMap + Multiple Linked Lists

---

## Recognition Triggers

| Trigger | Why LFU |
|---------|---------|
| "Evict least frequently used" | Core LFU requirement |
| "Tie-break with least recently used" | Two-level ordering |
| "O(1) all operations" | Needs careful structure design |
| "Cache with frequency tracking" | LFU variant |

---

## The Architecture

```
┌─────────────────────────────────────────────────────────┐
│                     LFU Cache                           │
├─────────────────────────────────────────────────────────┤
│  keyValFreq:  key → (value, freq)                       │
│  freqList:    freq → list<key>  [back=LRU, front=MRU]   │
│  keyIter:     key → iterator into freqList[freq]        │
│  minFreq:     int (minimum frequency in system)         │
└─────────────────────────────────────────────────────────┘

Example state:
  minFreq = 1
  freqList[1] = [D, E]    (E is LRU at freq 1)
  freqList[2] = [B, C]    (C is LRU at freq 2)
  freqList[3] = [A]       (only A at freq 3)
```

---

## Algorithm Walkthrough

### GET(key)
```
1. If key not in keyValFreq: return -1
2. Call updateFreq(key) to move to next frequency
3. Return keyValFreq[key].value
```

### PUT(key, value)
```
1. If capacity == 0: return
2. If key exists:
   - Update value
   - Call updateFreq(key)
   - return
3. If at capacity:
   - Evict: remove back of freqList[minFreq]
   - Clean up all three maps
4. Insert new key:
   - minFreq = 1
   - Add to freqList[1].front()
   - Update all three maps
```

### UPDATE_FREQ(key)
```
1. Get current frequency
2. Remove key from freqList[currFreq]
3. If freqList[currFreq] is now empty:
   - Erase it
   - If currFreq == minFreq: minFreq++
4. Add key to freqList[currFreq + 1].front()
5. Update keyValFreq[key].freq = currFreq + 1
6. Update keyIter[key] = new iterator
```

---

## Critical Insight: minFreq Management

```cpp
// When moving key from freq to freq+1:
if (freqList[currFreq].empty()) {
    freqList.erase(currFreq);
    if (minFreq == currFreq) {
        minFreq++;  // Safe because we just added to currFreq+1
    }
}

// When inserting new key:
minFreq = 1;  // New keys always start at frequency 1
```

---

## C++11 Implementation Notes

```cpp
// Use std::list for O(1) insert/erase with stable iterators
std::unordered_map<int, std::list<int>> freqList;

// Store iterators - they remain valid after other operations
std::unordered_map<int, std::list<int>::iterator> keyIter;

// Erase by iterator is O(1)
freqList[currFreq].erase(keyIter[key]);

// push_front for MRU position
freqList[nextFreq].push_front(key);
keyIter[key] = freqList[nextFreq].begin();
```

---

## Comparison: LRU vs LFU

| Aspect | LRU | LFU |
|--------|-----|-----|
| Eviction criteria | Least recently used | Least frequently used |
| Ordering | Single level (time) | Two levels (freq, then time) |
| Data structures | 1 HashMap + 1 List | 3 HashMaps + Multiple Lists |
| Complexity | Simpler | More complex |
| Use case | General caching | Hot/cold data distinction |

---

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Key→Value,Freq** | `unordered_map<int, pair<int,int>>` | O(1) lookup |
| **Freq→Keys** | `unordered_map<int, list<int>>` | O(1) freq bucket access |
| **Key→Iterator** | `unordered_map<int, list<int>::iterator>` | O(1) position access |
| **Each freq list** | `std::list<int>` | O(1) insert/erase, stable iterators |

---

## Interview Discussion Points

1. **Why not just track frequency in LRU?**
   - Need to find LFU across all keys in O(1)
   - Requires bucketing by frequency

2. **Why track minFreq?**
   - Eviction must be O(1)
   - Without minFreq, would need to scan all frequencies

3. **Why list per frequency, not just one list?**
   - Need LRU within each frequency
   - Moving between frequencies must be O(1)

4. **Memory overhead?**
   - 3 hash maps + list nodes
   - Trade-off: space for time

---

## Edge Cases

1. **Capacity 0**: All operations are no-ops
2. **Single element**: Edge case for minFreq update
3. **Update existing key**: Don't evict, just update
4. **All same frequency**: Pure LRU behavior within that bucket

---

## Related Problems

- LRU Cache (simpler version)
- Design Twitter (frequency-based ranking)
- Top K Frequent Elements (frequency tracking)
