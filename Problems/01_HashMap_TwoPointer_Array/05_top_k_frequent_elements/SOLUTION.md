# Top K Frequent Elements - Solution

## The Core Insight

Two-phase problem: (1) count frequencies, (2) find top K. Multiple approaches for phase 2, each with different trade-offs.

## Approach 1: HashMap + Sort

### Algorithm Steps

```
1. Count frequencies: HashMap<element, count>
2. Create vector of pairs: (count, element)
3. Sort by count descending
4. Take first K elements
```

### Complexity
- Time: O(n + m log m) where m = unique elements
- Space: O(m)

Simple but not optimal. Sorting all when we only need top K.

## Approach 2: HashMap + Min-Heap of Size K

### Why It Works

Maintain a min-heap of size K. The smallest frequency is always at top.
- If heap size < K: add element
- If current frequency > heap top: remove top, add current

At the end, heap contains K most frequent elements.

### Algorithm Steps

```
1. Count frequencies: HashMap<element, count>
2. Create min-heap of size K (ordered by frequency)
3. For each (element, count) in map:
   a. If heap.size() < K: push (count, element)
   b. Else if count > heap.top().count:
      - Pop smallest
      - Push current
4. Extract all elements from heap
```

### Walkthrough Example

```
nums = [1,1,1,2,2,3], k = 2

Step 1: Count → {1:3, 2:2, 3:1}

Step 2: Process with min-heap (size K=2)
  (1, count=3): heap = [(3,1)]         size=1 < 2, push
  (2, count=2): heap = [(2,2), (3,1)]  size=2, push
  (3, count=1): 1 < heap.top()=2       skip (1 not > 2)

Step 3: Heap contains (2,2) and (3,1) → elements [1, 2]
```

### Complexity
- Time: O(n + m log k)
- Space: O(m + k)

Better than sorting when k << m.

## Approach 3: Bucket Sort (Optimal)

### Why It Works

Frequency is bounded by array size n. Create n+1 buckets where bucket[i] contains elements with frequency i. Walk buckets from highest to lowest.

### Algorithm Steps

```
1. Count frequencies: HashMap<element, count>
2. Create buckets: vector<vector<int>> of size n+1
3. For each (element, count): buckets[count].push_back(element)
4. Walk buckets from n down to 1:
   - Add elements until we have K
```

### Walkthrough Example

```
nums = [1,1,1,2,2,3], k = 2

Step 1: Count → {1:3, 2:2, 3:1}

Step 2: Buckets (size 7, indices 0-6)
  bucket[1] = [3]    (frequency 1)
  bucket[2] = [2]    (frequency 2)
  bucket[3] = [1]    (frequency 3)

Step 3: Walk from bucket[6] down
  bucket[6]: empty
  bucket[5]: empty
  bucket[4]: empty
  bucket[3]: [1] → result = [1], need 1 more
  bucket[2]: [2] → result = [1, 2], done!
```

### Complexity
- Time: O(n)
- Space: O(n)

Optimal time complexity - no log factors.

## Comparison

| Approach | Time | Space | Best When |
|----------|------|-------|-----------|
| Sort | O(n + m log m) | O(m) | Simple, small m |
| Min-Heap | O(n + m log k) | O(m + k) | k << m |
| Bucket Sort | O(n) | O(n) | Need optimal time |

## C++ Implementation: Min-Heap

```cpp
// Min-heap: smallest count at top
auto cmp = [](pair<int,int>& a, pair<int,int>& b) {
    return a.second > b.second;  // Note: > for min-heap
};
priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);
```

## Edge Cases

1. **k equals unique count**: Return all unique elements
2. **All same element**: [1,1,1] k=1 → [1]
3. **Tie in frequency**: Any valid selection okay (problem allows)

## Why Bucket Sort Works Here

The frequency range is naturally bounded:
- Minimum frequency: 1
- Maximum frequency: n (one element repeated n times)

This bounded range enables O(n) counting sort principles.
