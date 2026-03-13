# Heap / Priority Queue

## Relevance

Heaps provide **O(log n) insert and O(1) access to min/max element**. They're essential for problems involving "top K", "merge sorted streams", and any scenario needing efficient priority-based access.

**In practice**: Render queue scheduling, task prioritization, finding top assets by usage, merge sorting file segments, and real-time event processing.

---

## C++ STL Tools

```cpp
#include <queue>           // priority_queue
#include <vector>
#include <functional>      // greater<T>

// MAX-HEAP (default)
std::priority_queue<int> maxHeap;
maxHeap.push(5);           // O(log n)
int top = maxHeap.top();   // O(1) - largest element
maxHeap.pop();             // O(log n)
bool empty = maxHeap.empty();
int size = maxHeap.size();

// MIN-HEAP
std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

// Custom comparator
auto cmp = [](const auto& a, const auto& b) {
    return a.priority < b.priority;  // Max-heap by priority
};
std::priority_queue<Task, std::vector<Task>, decltype(cmp)> pq(cmp);

// With pairs (sorts by first, then second)
std::priority_queue<std::pair<int, int>> pq;  // Max by first
std::priority_queue<
    std::pair<int, int>,
    std::vector<std::pair<int, int>>,
    std::greater<std::pair<int, int>>
> minPQ;  // Min by first
```

---

## Detection Patterns

### Heap Problem Signals
| Signal | Example |
|--------|---------|
| "**Kth largest/smallest**" | Kth Largest Element |
| "**Top K**" | Top K Frequent |
| "**Merge K sorted**" | Merge K Sorted Lists |
| "Median of stream" | Find Median |
| "Schedule by priority" | Task Scheduler |
| "Continuously get min/max" | Sliding window max |
| "**Shortest path** (weighted)" | Dijkstra's Algorithm |

### Keywords
- "kth", "top k"
- "priority"
- "merge sorted"
- "median"
- "schedule"
- "minimum/maximum continuously"
- "shortest path" (weighted graph)

---

## How to Think About These Problems

### The Heap Mental Model

```
Heap = Complete binary tree with heap property
Max-heap: Parent >= children
Min-heap: Parent <= children

        9                    1
       / \                  / \
      7   8      vs        3   2
     / \ / \              / \ / \
    4  5 6  3            5  4 7  8
   [Max-heap]           [Min-heap]

Array representation: [9, 7, 8, 4, 5, 6, 3]
Parent of i: (i-1)/2
Children of i: 2i+1, 2i+2
```

### Min-Heap for "K Largest"
```
To find K LARGEST elements:
- Use MIN-heap of size K
- If new element > heap.top(), pop and push
- Heap always contains K largest seen so far
- top() is the Kth largest

Why min-heap? We want to discard smallest of K largest.
```

### Max-Heap for "K Smallest"
```
To find K SMALLEST elements:
- Use MAX-heap of size K
- If new element < heap.top(), pop and push
- top() is the Kth smallest
```

### Two Heaps for Median
```
Left half (max-heap): smaller elements
Right half (min-heap): larger elements

Balance: |sizes| differ by at most 1
Median = top of larger heap, or average of both tops
```

---

## Solution Templates

### Kth Largest Element
```cpp
int findKthLargest(std::vector<int>& nums, int k) {
    // Min-heap of size k
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop();  // Remove smallest
        }
    }

    return minHeap.top();  // Kth largest
}
```

### Top K Frequent Elements
```cpp
std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
    // Count frequencies
    std::unordered_map<int, int> freq;
    for (int num : nums) {
        freq[num]++;
    }

    // Min-heap by frequency
    auto cmp = [](const auto& a, const auto& b) {
        return a.second > b.second;  // Min by frequency
    };
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        decltype(cmp)
    > minHeap(cmp);

    for (auto& [num, count] : freq) {
        minHeap.push({num, count});
        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }

    std::vector<int> result;
    while (!minHeap.empty()) {
        result.push_back(minHeap.top().first);
        minHeap.pop();
    }

    return result;
}
```

### Merge K Sorted Lists
```cpp
ListNode* mergeKLists(std::vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) {
        return a->val > b->val;  // Min-heap
    };
    std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(cmp)> pq(cmp);

    // Add all heads
    for (ListNode* head : lists) {
        if (head) pq.push(head);
    }

    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (!pq.empty()) {
        ListNode* smallest = pq.top();
        pq.pop();

        tail->next = smallest;
        tail = tail->next;

        if (smallest->next) {
            pq.push(smallest->next);
        }
    }

    return dummy.next;
}
```

### Dijkstra's Shortest Path
```cpp
std::vector<int> dijkstra(int n,
    std::vector<std::vector<std::pair<int, int>>>& adj,
    int src) {

    std::vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    // Min-heap: {distance, node}
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > pq;

    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // Skip if we've found a better path
        if (d > dist[u]) continue;

        for (auto [v, weight] : adj[u]) {
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}
```

### Find Median from Data Stream
```cpp
class MedianFinder {
    std::priority_queue<int> maxHeap;  // Left half (smaller)
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;  // Right half (larger)

public:
    void addNum(int num) {
        // Add to appropriate heap
        if (maxHeap.empty() || num <= maxHeap.top()) {
            maxHeap.push(num);
        } else {
            minHeap.push(num);
        }

        // Balance heaps
        if (maxHeap.size() > minHeap.size() + 1) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } else if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }

    double findMedian() {
        if (maxHeap.size() > minHeap.size()) {
            return maxHeap.top();
        }
        return (maxHeap.top() + minHeap.top()) / 2.0;
    }
};
```

### K Closest Points to Origin
```cpp
std::vector<std::vector<int>> kClosest(
    std::vector<std::vector<int>>& points, int k) {

    // Max-heap by distance (to keep K smallest)
    auto cmp = [](const auto& a, const auto& b) {
        return a[0]*a[0] + a[1]*a[1] < b[0]*b[0] + b[1]*b[1];
    };
    std::priority_queue<
        std::vector<int>,
        std::vector<std::vector<int>>,
        decltype(cmp)
    > maxHeap(cmp);

    for (auto& point : points) {
        maxHeap.push(point);
        if (maxHeap.size() > k) {
            maxHeap.pop();
        }
    }

    std::vector<std::vector<int>> result;
    while (!maxHeap.empty()) {
        result.push_back(maxHeap.top());
        maxHeap.pop();
    }

    return result;
}
```

---

## Heap Patterns

### Fixed-Size Heap for Top/Bottom K
```cpp
// For K largest: min-heap of size K
// For K smallest: max-heap of size K
// For Kth largest: min-heap.top() after processing all

for (auto& item : items) {
    heap.push(item);
    if (heap.size() > k) {
        heap.pop();  // Remove least interesting
    }
}
```

### Two Heaps for Median/Balance
```cpp
// Max-heap for lower half
// Min-heap for upper half
// Keep balanced: sizes differ by at most 1
// Median accessible in O(1)
```

### Lazy Deletion
```cpp
// When can't directly delete from heap:
// Mark as deleted, skip when popping
while (!heap.empty() && isDeleted[heap.top()]) {
    heap.pop();
}
```

---

## Common Mistakes

1. **Wrong heap type**
   ```cpp
   // For K largest: use MIN-heap (counterintuitive!)
   // For K smallest: use MAX-heap
   ```

2. **Default is max-heap**
   ```cpp
   // std::priority_queue<int> is MAX-heap
   // For min-heap, need: priority_queue<int, vector<int>, greater<int>>
   ```

3. **Forgetting to check empty**
   ```cpp
   // top() and pop() on empty heap is undefined
   if (!pq.empty()) { /* safe */ }
   ```

4. **Comparator confusion**
   ```cpp
   // In priority_queue, comparator returns true if first arg has LOWER priority
   // For max-heap: return a < b (smaller has lower priority)
   // For min-heap: return a > b (larger has lower priority)
   ```

5. **Not using pairs correctly**
   ```cpp
   // priority_queue sorts by first, then second
   // {distance, node} sorts by distance first (what we want for Dijkstra)
   ```

---

## Complexity Analysis

| Operation | Time |
|-----------|------|
| push | O(log n) |
| pop | O(log n) |
| top | O(1) |
| Build heap (heapify) | O(n) |
| Find Kth largest | O(n log k) |
| Merge K sorted lists | O(N log k) |
| Dijkstra | O((V + E) log V) |

Where k = heap size, n = total elements, N = total elements across lists

---

## Heap vs Alternatives

| Need | Best Choice |
|------|-------------|
| Single min/max | Just track it O(1) |
| Kth element (static) | Quickselect O(n) avg |
| Top K (streaming) | Heap O(n log k) |
| All sorted | Sort O(n log n) |
| Median of stream | Two heaps |
| Shortest path (weighted) | Dijkstra with heap |
| Task scheduling | Heap |

---

## Interview Tips

1. **State heap type clearly**: "I'll use a min-heap of size K"
2. **Explain counterintuitive choice**: "Min-heap for K largest because..."
3. **Know the STL syntax**: The `greater<int>` pattern
4. **Consider alternatives**: Quickselect for static kth element
5. **Mention complexity**: "O(n log k) which is better than O(n log n) sort"

---

## Problems in This Category

| # | Problem | Heap Usage |
|---|---------|------------|
| 61 | Kth Largest Element | Min-heap of size K |
| 62 | Dijkstra's Shortest Path | Min-heap for distances |
