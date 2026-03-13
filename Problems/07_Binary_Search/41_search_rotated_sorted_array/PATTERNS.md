# Patterns to Recognize - Search in Rotated Sorted Array

## Pattern Category
**Modified Binary Search**

## Recognition Triggers

1. **"Rotated sorted array"** - One half always sorted
2. **"Search in O(log n)"** - Binary search
3. **"Find target"** - Return index

## Key Insight

In rotated sorted array, at least one half is always sorted.
Check which half is sorted, then check if target is in that range.

## The Template

```cpp
int search(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) return mid;

        // Check which half is sorted
        if (nums[left] <= nums[mid]) {
            // Left half is sorted
            if (target >= nums[left] && target < nums[mid]) {
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        } else {
            // Right half is sorted
            if (target > nums[mid] && target <= nums[right]) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
    }

    return -1;
}
```

## Visual Example

```
[4, 5, 6, 7, 0, 1, 2], target = 0

mid = 3, nums[mid] = 7
Left [4,5,6,7] is sorted (nums[0]=4 <= nums[3]=7)
target=0 not in [4,7], go right

mid = 5, nums[mid] = 1
Left [0,1] is sorted (nums[4]=0 <= nums[5]=1)
target=0 in [0,1), go left

mid = 4, nums[mid] = 0 ← Found!
```

## Time & Space Complexity

- Time: O(log n)
- Space: O(1)

## Common Mistakes

1. **Checking sorted half**: Use `<=` not `<` for `nums[left] <= nums[mid]`
2. **Range checking**: Target must be strictly in range to go that direction
3. **Edge case with duplicates**: This solution assumes no duplicates

## With Duplicates

If duplicates allowed, worst case becomes O(n):
```cpp
if (nums[left] == nums[mid]) {
    left++;  // Can't determine, shrink
    continue;
}
```

## Interview Discussion Points

1. **Why `left + (right - left) / 2` instead of `(left + right) / 2`?**
   - Prevents integer overflow when left + right > INT_MAX
   - Standard interview best practice

2. **Why `<=` in `nums[left] <= nums[mid]`?**
   - Handles case when left == mid (subarray of size 1-2)
   - Without `=`, would incorrectly go to else branch

3. **How to handle duplicates?**
   - When `nums[left] == nums[mid]`, can't determine which half is sorted
   - Shrink with `left++` and continue
   - Worst case degrades to O(n)

4. **Common interview question:**
   - "Sorted and rotated array, find key"
   - Be prepared for follow-up: find rotation point

## C++11 Specific Notes

```cpp
// Binary Search in C++11
#include <vector>

// Standard binary search template
int left = 0, right = nums.size() - 1;

while (left <= right) {
    // Overflow-safe midpoint
    int mid = left + (right - left) / 2;

    // C++11: size_t to int conversion (be careful with empty vectors)
    // Safe if you check nums.empty() first
}

// Note: std::lower_bound won't work here
// because array is not fully sorted
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Container** | `std::vector<int>` | O(1) random access |
| **Midpoint** | Manual calculation | Overflow-safe formula |
| **Comparison** | Standard operators | No custom comparator needed |

**Note:** Standard `std::binary_search` and `std::lower_bound` require sorted ranges. For rotated arrays, implement manually.

## Related Problems

- Find Minimum in Rotated Sorted Array
- Search in Rotated Sorted Array II (with duplicates)
- Rotation Count
