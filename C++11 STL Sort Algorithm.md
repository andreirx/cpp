## C++11 STL Sort Algorithm


### Standard Sort (`std::sort`)

`std::sort` is a highly optimized, comparison-based sorting algorithm operating on a half-open range `[first, last)`. It strictly requires Random Access Iterators (e.g., `std::vector::iterator`, raw pointers). It is not a stable sort; equal elements are not guaranteed to retain their original relative order.

#### Under the Hood

**Implementation: Introsort (Introverted Sort)**
C++11 mandates a worst-case time complexity of O(N log N) for `std::sort`. To achieve this while maintaining low constant overhead, standard libraries (like libstdc++ and libc++) implement Introsort, a hybrid sorting algorithm combining three algorithms:

1.  **Quicksort:** The primary engine. It selects a pivot (often via median-of-three) and partitions the array. It offers superior cache locality and speed for the average case.
2.  **Heapsort:** The worst-case safety net. Quicksort degrades to O(N²) when partitioning highly unbalanced arrays. The algorithm tracks the recursion depth. If the depth exceeds `2 * floor(log2(N))`, the algorithm abruptly switches the current partition to Heapsort, guaranteeing O(N log N) worst-case time.
3.  **Insertion Sort:** The small-dataset optimizer. The overhead of recursive calls and pivot selection in Quicksort is inefficient for tiny arrays. When a partition's size drops below a specific threshold (typically 16 elements), the algorithm either sorts it immediately using Insertion Sort or leaves it unsorted, running a single global Insertion Sort pass over the nearly-sorted array at the very end.

**Data Types and Requirements:**
*   Operates in-place on continuous memory layouts or indexed containers.
*   Requires `operator<` defined for the element type, or a custom strict-weak-ordering comparator.
*   Types must be MoveConstructible and MoveAssignable. Elements are swapped (`std::swap`), invoking move semantics if available, avoiding deep copies during reordering.

#### Big-O Complexity

*   **Time (Best / Average / Worst):** O(N log N). The heuristic switch to Heapsort eliminates the O(N²) Quicksort worst-case.
*   **Space:** O(log N). The algorithm requires auxiliary stack space for Quicksort recursion. The Heapsort and Insertion Sort phases are strictly O(1) auxiliary space.

#### Memory Layout & Introsort State Diagram

```text[ Initial Array: N Elements ]
+--------------------------------------------------------------+
| 85 | 24 | 63 | 45 | 17 | 31 | 96 | 50 | ... (N elements)     |
+--------------------------------------------------------------+
                              |[ Quicksort Partitioning (Median-of-three pivot) ]
                              |
             +----------------+----------------+
             |                                 |[ Sub-array A: Elements < Pivot ]    [ Sub-array B: Elements > Pivot ]
             |                                 |[ Size > 16? ]                    [ Recursion Depth > 2*log2(N)? ]
     |            |                    |                              |
    YES           NO                  YES                             NO
     |            |                    |                              |
[ Recurse  ] [ INSERTION SORT ]    [ HEAPSORT ]                   [ Recurse  ]
[ Quicksort] [ Fast O(N^2) for][ Guarantees O(N log N) ]      [ Quicksort]
             [ small cache loc]    [ Strict O(1) space     ]
```

#### Typical Usage Scenarios

1.  **Pre-computation for Binary Search:** Data must be sorted before `std::binary_search`, `std::lower_bound`, or `std::upper_bound` can be utilized.
2.  **Duplicate Elimination:** Grouping identical elements adjacently to allow `std::unique` to strip them out.
3.  **Sweep-Line Algorithms:** Sorting geometric events by X or Y coordinates before processing.
4.  **Priority Resolution:** Sorting task structs by deadline or priority level when a dynamic `std::priority_queue` is unnecessary.

#### Standard Usage Example (C++11)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

struct Task {
    int id;
    int priority;
};

int main() {
    std::vector<Task> tasks = { {1, 50}, {2, 10}, {3, 90}, {4, 10} };

    // 1. Default sort (requires operator<, not defined for Task, will fail to compile).
    // std::sort(tasks.begin(), tasks.end()); 

    // 2. Custom Comparator via C++11 Lambda
    // Sorts descending by priority. If priorities are equal, sorts ascending by id.
    std::sort(tasks.begin(), tasks.end(),[](const Task& a, const Task& b) {
        if (a.priority != b.priority) {
            return a.priority > b.priority; 
        }
        return a.id < b.id; // Strict weak ordering dictates returning false for equality
    });

    return 0;
}
```

---

### Alternatives: Merge Sort and Insertion Sort

If standard `std::sort` is restricted, or stability is required (Merge Sort), implementations must be provided manually.

#### 1. Merge Sort
A divide-and-conquer algorithm. It divides the array into halves, recursively sorts them, and merges the sorted halves. It is a **stable** sort (preserves order of equal elements). `std::stable_sort` uses a variant of this under the hood.

**Complexity:** O(N log N) Time, O(N) Space (requires an auxiliary buffer to merge).

```cpp
#include <vector>

// Helper to merge two sorted halves into the buffer, then copy back
template <typename T>
void merge(std::vector<T>& arr, int left, int mid, int right, std::vector<T>& buffer) {
    int i = left;
    int j = mid + 1;
    int k = left;

    // Merge elements maintaining sorted order
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) { // <= ensures stability
            buffer[k++] = std::move(arr[i++]);
        } else {
            buffer[k++] = std::move(arr[j++]);
        }
    }

    // Copy remaining elements from the left half
    while (i <= mid) {
        buffer[k++] = std::move(arr[i++]);
    }

    // Copy remaining elements from the right half
    while (j <= right) {
        buffer[k++] = std::move(arr[j++]);
    }

    // Move merged elements back to original array
    for (int idx = left; idx <= right; ++idx) {
        arr[idx] = std::move(buffer[idx]);
    }
}

// Recursive division
template <typename T>
void mergeSortImpl(std::vector<T>& arr, int left, int right, std::vector<T>& buffer) {
    if (left >= right) return;

    int mid = left + (right - left) / 2; // Prevents integer overflow
    mergeSortImpl(arr, left, mid, buffer);
    mergeSortImpl(arr, mid + 1, right, buffer);
    merge(arr, left, mid, right, buffer);
}

// Main API interface: Allocates the O(N) buffer exactly once.
template <typename T>
void mergeSort(std::vector<T>& arr) {
    if (arr.size() < 2) return;
    std::vector<T> buffer(arr.size());
    mergeSortImpl(arr, 0, arr.size() - 1, buffer);
}
```

#### 2. Insertion Sort
Builds the sorted array one element at a time. It iterates through the input, comparing the current element with preceding elements, shifting the preceding elements rightward until the correct placement is found.

**Complexity:** Best O(N) Time (if already sorted), Worst/Average O(N²) Time, O(1) Space.

**Under the hood detail:** Optimal for micro-arrays or nearly sorted data. Shifting operations invoke move semantics (`std::move`) in C++11, reducing byte-copying overhead for heavy objects.

```cpp
#include <vector>
#include <utility>

template <typename T>
void insertionSort(std::vector<T>& arr) {
    const int n = arr.size();
    for (int i = 1; i < n; ++i) {
        T key = std::move(arr[i]); // Extract element to create a "hole"
        int j = i - 1;

        // Shift elements greater than key to the right
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = std::move(arr[j]);
            j--;
        }
        // Insert key into the correct position
        arr[j + 1] = std::move(key);
    }
}
```
