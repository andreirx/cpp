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

### What is Quickselect?

Quickselect finds the kth smallest element without fully sorting. The key idea:
a single partition step places one element at its final sorted position. If that
position is k, we're done. If not, we only recurse into the half that contains k.

**Contrast with quicksort:** Quicksort recurses into BOTH halves (total work:
O(n log n)). Quickselect recurses into ONE half (total work: O(n) average).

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

### The Lomuto Partition Scheme

The partition function above uses the **Lomuto** scheme (named after Nico Lomuto).
It maintains an invariant using pointer `i`:

```
[  ≤ pivot  |  > pivot  |  unscanned  | pivot ]
 left      i-1    i      j           right-1  right

i = boundary between "≤ pivot" and "> pivot" regions
j = scan pointer moving left to right
```

**Step by step:**
1. Choose last element as pivot
2. `i` starts at `left` (everything before `i` is ≤ pivot)
3. `j` scans from `left` to `right-1`:
   - If `nums[j] <= pivot`: swap `nums[j]` into the ≤ region (swap with `nums[i]`,
     advance `i`)
   - If `nums[j] > pivot`: leave it in place, advance `j` only
4. Swap pivot (`nums[right]`) with `nums[i]` — pivot is now at index `i`
5. Return `i` — this is the pivot's final sorted position

**Post-condition:** `nums[i]` is in its correct sorted position. Everything at
indices `[left, i-1]` is ≤ `nums[i]`. Everything at `[i+1, right]` is > `nums[i]`.

### Why Quickselect is O(n) Average

After partition, the pivot lands at position p. We recurse into only one side:

```
Level 0: partition entire array     → n comparisons
Level 1: partition ~half            → n/2 comparisons (expected)
Level 2: partition ~quarter         → n/4 comparisons (expected)
...

Total = n + n/2 + n/4 + n/8 + ...
      = n × (1 + 1/2 + 1/4 + 1/8 + ...)
      = n × 2
      = O(n)
```

This is a geometric series with ratio 1/2, converging to 2n. The "expected" part
comes from the assumption that a random pivot splits the array roughly in half.
On average, any pivot in the middle 50% of elements gives at most a 3:1 split,
which still produces a geometric series (converges to 4n instead of 2n).

### Why O(n²) Worst Case

If the pivot is always the smallest or largest element, partition produces splits
of size (n-1) and 0:

```
Level 0: n comparisons, recurse into n-1
Level 1: n-1 comparisons, recurse into n-2
...
Total = n + (n-1) + (n-2) + ... + 1 = n(n+1)/2 = O(n²)
```

This happens when the array is already sorted and the pivot is always the last
element (which is the maximum).

### Randomized Pivot

To avoid worst case:
```cpp
int randomPivot = left + rand() % (right - left + 1);
swap(nums[randomPivot], nums[right]);
// Then partition as usual
```

Randomization makes the O(n²) worst case depend on random coin flips rather
than input order. The probability of consistently bad pivots is exponentially
small: roughly (1/2)^n for n consecutive bad choices.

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

### What nth_element Does Internally

`nth_element` uses **Introselect** — a hybrid algorithm that starts with quickselect
but falls back to median-of-medians if recursion depth exceeds a threshold.

**Post-condition:** After `nth_element(begin, nth, end)`:
- The element at `nth` is the element that would be there if the range were sorted
- All elements before `nth` are ≤ `*nth`
- All elements after `nth` are ≥ `*nth`
- The elements within each partition are NOT sorted

**Guaranteed O(n) worst case** (since C++17 via Introselect). Median-of-medians
is the fallback that prevents the O(n²) degeneration of pure quickselect.

### What partial_sort Does Internally

`partial_sort(begin, middle, end)` sorts the first `middle - begin` elements.
Internally it builds a max-heap of size k from the first k elements, then scans
the remaining elements, swapping into the heap if smaller than the heap's maximum.
Finally it sorts the heap.

**Time:** O(n log k) — same as the min-heap approach above, but packaged in one
STL call.

## Edge Cases

1. **k = 1**: Maximum element
2. **k = n**: Minimum element
3. **All same elements**: Return that element
4. **Duplicates**: Work correctly (not distinct Kth)
