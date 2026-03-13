# Binary Search Variants

## Relevance

Binary search achieves **O(log n)** by halving the search space each iteration. Beyond simple array lookup, it solves optimization problems by searching over answer spaces.

**In practice**: Search in sorted data, finding thresholds, optimization problems (minimum time to complete, maximum capacity), and any problem where you can binary search on the answer.

---

## C++ STL Tools

```cpp
#include <algorithm>       // binary_search, lower_bound, upper_bound
#include <vector>

// STL binary search functions
std::binary_search(v.begin(), v.end(), target);  // Returns bool

// lower_bound: first element >= target
auto it = std::lower_bound(v.begin(), v.end(), target);

// upper_bound: first element > target
auto it = std::upper_bound(v.begin(), v.end(), target);

// Convert iterator to index
int idx = it - v.begin();
// or: int idx = std::distance(v.begin(), it);

// Custom comparator
std::lower_bound(v.begin(), v.end(), target,
    [](const auto& a, const auto& b) { return a < b; });
```

---

## Detection Patterns

### Binary Search Signals
| Signal | Example |
|--------|---------|
| "Sorted array" | Classic binary search |
| "Rotated sorted array" | Search in rotated |
| "Find minimum/maximum that satisfies" | Koko Eating Bananas |
| "Minimize the maximum" | Split array largest sum |
| "Maximize the minimum" | Aggressive cows |
| "Find peak/valley" | Find Peak Element |
| "Feasibility check with monotonic result" | Answer space search |

### Keywords
- "sorted"
- "search"
- "find in O(log n)"
- "minimum capacity/speed/time"
- "can you do X in Y time?"
- "peak", "local maximum"

---

## How to Think About These Problems

### The Binary Search Mental Model

```
Binary search requires a DECISION PROPERTY that:
1. Has a "boundary" - divides array into TRUE and FALSE regions
2. Is MONOTONIC - all TRUEs on one side, all FALSEs on other

[F, F, F, F, T, T, T, T, T]
             ↑
        First TRUE (or last FALSE)
```

### Classic Binary Search
```
Array:   [1, 3, 5, 7, 9, 11, 13, 15]
Target:  7

          L           M            R
Step 1:  [1, 3, 5, 7, 9, 11, 13, 15]  M=7? Yes! Found.

If not found, L will be insertion point
```

### Binary Search on Answer Space
```
Problem: "What is the minimum speed to finish in H hours?"

Speed space: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
             [N, N, N, N, Y, Y, Y, Y, Y, Y]  (can finish in H hours?)
                         ↑
                    First YES = answer

Binary search for the first speed where canFinish(speed) is TRUE
```

### The Two Pointers Template

```cpp
// Template 1: Find exact match
int left = 0, right = n - 1;
while (left <= right) {
    int mid = left + (right - left) / 2;
    if (nums[mid] == target) return mid;
    else if (nums[mid] < target) left = mid + 1;
    else right = mid - 1;
}
return -1;  // Not found

// Template 2: Find boundary (first TRUE)
int left = 0, right = n;  // Note: right = n, not n-1
while (left < right) {
    int mid = left + (right - left) / 2;
    if (condition(mid)) right = mid;     // mid might be answer
    else left = mid + 1;                  // mid definitely not answer
}
return left;  // First position where condition is true
```

---

## Solution Templates

### Classic Binary Search
```cpp
int binarySearch(std::vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;  // Avoid overflow

        if (nums[mid] == target) {
            return mid;
        } else if (nums[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}
```

### Search in Rotated Sorted Array
```cpp
int search(std::vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) return mid;

        // Determine which half is sorted
        if (nums[left] <= nums[mid]) {
            // Left half is sorted
            if (nums[left] <= target && target < nums[mid]) {
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        } else {
            // Right half is sorted
            if (nums[mid] < target && target <= nums[right]) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
    }

    return -1;
}
```

### Find Minimum in Rotated Array
```cpp
int findMin(std::vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[right]) {
            // Minimum is in right half
            left = mid + 1;
        } else {
            // Minimum is in left half (including mid)
            right = mid;
        }
    }

    return nums[left];
}
```

### Search 2D Matrix
```cpp
bool searchMatrix(std::vector<std::vector<int>>& matrix, int target) {
    if (matrix.empty()) return false;

    int m = matrix.size(), n = matrix[0].size();
    int left = 0, right = m * n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int val = matrix[mid / n][mid % n];  // Convert 1D to 2D

        if (val == target) return true;
        else if (val < target) left = mid + 1;
        else right = mid - 1;
    }

    return false;
}
```

### Koko Eating Bananas (Binary Search on Answer)
```cpp
int minEatingSpeed(std::vector<int>& piles, int h) {
    int left = 1;
    int right = *std::max_element(piles.begin(), piles.end());

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (canFinish(piles, mid, h)) {
            right = mid;  // mid might be answer, try smaller
        } else {
            left = mid + 1;  // mid too slow
        }
    }

    return left;
}

bool canFinish(std::vector<int>& piles, int speed, int h) {
    int hours = 0;
    for (int pile : piles) {
        hours += (pile + speed - 1) / speed;  // Ceiling division
    }
    return hours <= h;
}
```

### Find Peak Element
```cpp
int findPeakElement(std::vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[mid + 1]) {
            // Descending, peak is at mid or left
            right = mid;
        } else {
            // Ascending, peak is to the right
            left = mid + 1;
        }
    }

    return left;
}
```

---

## Binary Search Patterns

### Finding First/Last Occurrence
```cpp
// First occurrence of target
int firstOccurrence(std::vector<int>& nums, int target) {
    int left = 0, right = nums.size();
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] >= target) right = mid;
        else left = mid + 1;
    }
    return (left < nums.size() && nums[left] == target) ? left : -1;
}

// Last occurrence of target
int lastOccurrence(std::vector<int>& nums, int target) {
    int left = 0, right = nums.size();
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] > target) right = mid;
        else left = mid + 1;
    }
    return (left > 0 && nums[left - 1] == target) ? left - 1 : -1;
}
```

### Binary Search on Answer Template
```cpp
// "Find minimum X such that condition(X) is true"
int binarySearchOnAnswer(int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(mid)) {
            hi = mid;      // mid works, try smaller
        } else {
            lo = mid + 1;  // mid doesn't work
        }
    }
    return lo;
}

// "Find maximum X such that condition(X) is true"
int binarySearchOnAnswerMax(int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;  // Note: round UP
        if (feasible(mid)) {
            lo = mid;      // mid works, try larger
        } else {
            hi = mid - 1;  // mid doesn't work
        }
    }
    return lo;
}
```

---

## Common Mistakes

1. **Integer overflow in mid calculation**
   ```cpp
   // Wrong: can overflow
   int mid = (left + right) / 2;

   // Right: prevents overflow
   int mid = left + (right - left) / 2;
   ```

2. **Infinite loop with wrong bounds**
   ```cpp
   // If using left < right, be careful about:
   // - mid = left + (right - left) / 2 rounds DOWN
   // - mid = left + (right - left + 1) / 2 rounds UP

   // Rounding matters when left + 1 == right
   ```

3. **Off-by-one in boundary conditions**
   ```cpp
   // Template 1: left <= right, return -1 if not found
   // Template 2: left < right, left is first position satisfying condition
   ```

4. **Forgetting to check bounds**
   ```cpp
   // After binary search, verify the found index is valid
   if (left < nums.size() && nums[left] == target)
   ```

---

## Complexity Analysis

| Problem | Time | Space |
|---------|------|-------|
| Classic binary search | O(log n) | O(1) |
| Rotated array search | O(log n) | O(1) |
| Binary search on answer | O(n log M) | O(1) |
| Search 2D matrix | O(log(m×n)) | O(1) |

---

## Template Selection Guide

| Scenario | Template |
|----------|----------|
| Find exact value | `while (left <= right)` |
| Find first position with property | `while (left < right)`, `right = mid` |
| Find last position with property | `while (left < right)`, round up, `left = mid` |
| Min value satisfying condition | First position template |
| Max value satisfying condition | Last position template |

---

## Interview Tips

1. **Clarify if sorted**: Binary search requires order
2. **Identify monotonic property**: What are you really searching for?
3. **Draw number line**: Visualize the search space
4. **Test boundaries**: Check left == right case
5. **Verify with examples**: Trace through with small inputs

---

## Problems in This Category

| # | Problem | Binary Search Type |
|---|---------|-------------------|
| 41 | Search Rotated Sorted Array | Modified classic |
| 42 | Find Min in Rotated Array | Find boundary |
| 43 | Search 2D Matrix | 1D on 2D |
| 44 | Koko Eating Bananas | Answer space |
| 45 | Find Peak Element | Local property |
