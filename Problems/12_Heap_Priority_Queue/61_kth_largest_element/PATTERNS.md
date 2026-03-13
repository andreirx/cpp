# Patterns to Recognize - Kth Largest Element

## Pattern Category
**Heap or Quickselect**

## Recognition Triggers

1. **"Kth largest/smallest"** - Partial sorting
2. **"O(n) average"** - Quickselect
3. **"O(n log k)"** - Heap approach

## Two Approaches

### 1. Min-Heap O(n log k)

```cpp
int findKthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }

    return minHeap.top();
}
```

### 2. Quickselect O(n) average

```cpp
int findKthLargest(vector<int>& nums, int k) {
    // k-th largest = (n-k)-th smallest in 0-indexed
    return quickselect(nums, 0, nums.size() - 1, nums.size() - k);
}

int quickselect(vector<int>& nums, int left, int right, int k) {
    int pivot = partition(nums, left, right);

    if (pivot == k) return nums[k];
    if (pivot < k) return quickselect(nums, pivot + 1, right, k);
    return quickselect(nums, left, pivot - 1, k);
}

int partition(vector<int>& nums, int left, int right) {
    int pivot = nums[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (nums[j] < pivot) {
            swap(nums[i++], nums[j]);
        }
    }
    swap(nums[i], nums[right]);
    return i;
}
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Min-Heap | O(n log k) | O(k) |
| Quickselect | O(n) average, O(n²) worst | O(1) |
| Sort | O(n log n) | O(1) |

## Why Min-Heap for Kth Largest?

Keep k largest elements in heap.
Min-heap top = smallest of k largest = kth largest.

## Quickselect Insight

Same as QuickSort, but only recurse on relevant half.
Average case: n + n/2 + n/4 + ... = 2n = O(n)

## When to Use Which?

- **Heap**: Predictable O(n log k), good when k << n
- **Quickselect**: O(n) average, but O(n²) worst case
- **Sort**: Simple, O(n log n), good for small n

## Randomized Quickselect

Avoid worst case with random pivot:
```cpp
int pivotIdx = left + rand() % (right - left + 1);
swap(nums[pivotIdx], nums[right]);
// Then partition as usual
```

## Common Mistakes

1. **Heap type**: Min-heap for kth largest, max-heap for kth smallest
2. **k vs n-k**: Converting between largest/smallest indices
3. **Quickselect base case**: When pivot == target index

## Interview Discussion Points

1. **Heap vs Quickselect tradeoff?**
   - Heap: O(n log k), predictable, good when k << n
   - Quickselect: O(n) average, but O(n²) worst case
   - For interviews, heap is safer to implement

2. **Why min-heap for kth LARGEST?**
   - Keep exactly k elements in heap
   - Min-heap: smallest is at top
   - After processing, top = kth largest

3. **Avoiding Quickselect worst case?**
   - Random pivot selection
   - Median of medians (O(n) guaranteed but complex)
   - For interviews, mention but implement heap

4. **Common heap question:**
   - Top K Frequent Elements also uses heap
   - Know both min-heap and max-heap patterns

## C++11 Specific Notes

```cpp
#include <queue>
#include <vector>
#include <functional>  // std::greater

// Min-heap in C++ (default is max-heap!)
std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

// Max-heap (default)
std::priority_queue<int> maxHeap;

// Heap operations
minHeap.push(num);
minHeap.top();   // Returns reference
minHeap.pop();   // Void return (C++ quirk)
minHeap.size();  // Returns size_t

// Quickselect uses swap
#include <algorithm>  // or <utility>
std::swap(nums[i], nums[j]);

// Random pivot (C++11)
#include <random>
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dis(left, right);
int pivotIdx = dis(gen);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Min-Heap** | `priority_queue<int, vector<int>, greater<int>>` | Keep k largest |
| **Max-Heap** | `priority_queue<int>` | Default behavior |
| **Swap** | `std::swap` | Quickselect partition |
| **Random** | `std::mt19937` + `uniform_int_distribution` | Random pivot (C++11) |

**Heap gotcha:** C++ `priority_queue` is max-heap by default. Use `std::greater<int>` comparator for min-heap.

## Related Problems

- Top K Frequent Elements
- Kth Smallest Element in Sorted Matrix
- Find K Closest Elements
