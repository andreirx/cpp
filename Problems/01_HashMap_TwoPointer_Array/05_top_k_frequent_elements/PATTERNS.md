# Patterns to Recognize - Top K Frequent Elements

## Pattern Category
**Top-K Selection** with frequency counting

## Recognition Triggers

1. **"Top K" / "K most"** - Heap or quickselect
2. **"Frequent"** - Need frequency count first
3. **"Better than O(n log n)"** - Can't sort all, use heap or bucket

## Mental Model

```
Step 1: Count frequencies (HashMap)
Step 2: Select top K (Heap or Bucket Sort)
```

## Approach Comparison

| Method | Time | Space | When to Use |
|--------|------|-------|-------------|
| Sort all | O(n log n) | O(n) | Simple, doesn't meet follow-up |
| Max-heap | O(n + u log u) | O(u) | When u (unique) is small |
| Min-heap size k | O(n log k) | O(k) | When k << n |
| Bucket sort | O(n) | O(n) | Optimal, interview gold |
| Quickselect | O(n) avg | O(u) | Alternative to bucket |

## Why Min-Heap for Top-K?

```
We want the k LARGEST frequencies.
Use MIN-heap of size k:
- Top of heap is the SMALLEST among k elements
- When heap has k elements and we find a larger one:
  - Pop the smallest (efficient: it's at top)
  - Push the new element
- At the end, heap contains k largest

If we used MAX-heap:
- We'd need to pop k times to get answers
- Or store everything and pop k times
```

## Bucket Sort Insight

```
Maximum frequency possible = n (all same element)
Create n+1 buckets indexed by frequency.
bucket[freq] = list of elements with that frequency

Iterate from highest bucket down, collect until we have k elements.
```

## Common Mistakes

1. **Using max-heap and popping k times**: Works but less elegant
2. **Forgetting frequency = 0 bucket is empty**: Start from n, not 0
3. **Not handling ties**: Problem says answer is unique, but know how to handle

## Related Problems

- Kth Largest Element in Array
- Sort Characters By Frequency
- Top K Frequent Words

## C++11 Priority Queue Notes

```cpp
// Min-heap (smallest on top)
std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

// Max-heap (default)
std::priority_queue<int> maxHeap;

// Custom comparator for pairs
auto cmp = [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
    return a.second > b.second;  // min-heap by second element
};
std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, decltype(cmp)> pq(cmp);
```
