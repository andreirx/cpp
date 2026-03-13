# Kth Largest Element - Solution

## The Core Insight

Multiple approaches: sort (simple), heap (efficient), quickselect (optimal average).

## Approach 1: Sort

```cpp
int findKthLargest(vector<int>& nums, int k) {
    sort(nums.begin(), nums.end(), greater<int>());
    return nums[k - 1];
}
```

**Time: O(n log n)**, **Space: O(1)**

## Approach 2: Min-Heap of Size K

### Why Min-Heap?

Maintain K largest elements. Min-heap top = smallest of K largest = Kth largest.

```cpp
int findKthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop();  // Remove smallest
        }
    }

    return minHeap.top();
}
```

**Time: O(n log k)**, **Space: O(k)**

### Walkthrough

```
nums = [3,2,1,5,6,4], k = 2

Process 3: heap = [3]
Process 2: heap = [2,3]
Process 1: heap = [1,2,3], size > k, pop 1 → [2,3]
Process 5: heap = [2,3,5], pop 2 → [3,5]
Process 6: heap = [3,5,6], pop 3 → [5,6]
Process 4: heap = [4,5,6], pop 4 → [5,6]

Top = 5 (2nd largest)
```

## Approach 3: Quickselect (Optimal Average)

### Why Quickselect?

Like quicksort but only recurse into one partition.

```cpp
int findKthLargest(vector<int>& nums, int k) {
    int target = nums.size() - k;  // Kth largest = (n-k)th smallest (0-indexed)
    return quickselect(nums, 0, nums.size() - 1, target);
}

int quickselect(vector<int>& nums, int left, int right, int k) {
    int pivot = partition(nums, left, right);

    if (pivot == k) return nums[pivot];
    if (pivot < k) return quickselect(nums, pivot + 1, right, k);
    return quickselect(nums, left, pivot - 1, k);
}

int partition(vector<int>& nums, int left, int right) {
    int pivot = nums[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (nums[j] <= pivot) {
            swap(nums[i], nums[j]);
            i++;
        }
    }
    swap(nums[i], nums[right]);
    return i;
}
```

**Time: O(n) average, O(n²) worst**, **Space: O(1)**

### Randomized Pivot

To avoid worst case:
```cpp
int randomPivot = left + rand() % (right - left + 1);
swap(nums[randomPivot], nums[right]);
// Then partition as usual
```

## Comparison

| Approach | Time (avg) | Time (worst) | Space |
|----------|------------|--------------|-------|
| Sort | O(n log n) | O(n log n) | O(1) |
| Min-Heap | O(n log k) | O(n log k) | O(k) |
| Quickselect | O(n) | O(n²) | O(1) |

## When to Use Which?

- **Sort**: Simple, when you need sorted array anyway
- **Min-Heap**: When k << n, or for streaming data
- **Quickselect**: When average O(n) is important, and worst case is acceptable

## C++ STL Options

```cpp
// Using nth_element (quickselect)
nth_element(nums.begin(), nums.begin() + k - 1, nums.end(), greater<int>());
return nums[k - 1];

// Using partial_sort
partial_sort(nums.begin(), nums.begin() + k, nums.end(), greater<int>());
return nums[k - 1];
```

## Edge Cases

1. **k = 1**: Maximum element
2. **k = n**: Minimum element
3. **All same elements**: Return that element
4. **Duplicates**: Work correctly (not distinct Kth)
