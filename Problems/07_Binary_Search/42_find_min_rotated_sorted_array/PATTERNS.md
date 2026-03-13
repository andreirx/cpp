# Patterns to Recognize - Find Minimum in Rotated Sorted Array

## Pattern Category
**Binary Search for Inflection Point**

## Recognition Triggers

1. **"Rotated sorted array"** - Has a pivot point
2. **"Find minimum"** - Find rotation point
3. **"O(log n)"** - Binary search

## Key Insight

Minimum is at the "pivot" - where rotation happened.
Compare mid with right to determine which side has minimum.

## The Template

```cpp
int findMin(vector<int>& nums) {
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

## Why Compare with Right, not Left?

```
[3, 4, 5, 1, 2]
    L     M  R

nums[M]=5 > nums[L]=3 → Left is sorted, but min could be right
nums[M]=5 > nums[R]=2 → Min is definitely on right!
```

Comparing with right gives us definitive information.

## Visual Example

```
[4, 5, 6, 7, 0, 1, 2]

mid=3, nums[mid]=7 > nums[right]=2
  → min is right of mid, left = 4

mid=5, nums[mid]=1 < nums[right]=2
  → min is at or left of mid, right = 5

mid=4, nums[mid]=0 < nums[right]=1
  → right = 4

left = right = 4, nums[4] = 0 ← Minimum!
```

## Time & Space Complexity

- Time: O(log n)
- Space: O(1)

## Common Mistakes

1. **Using `left <= right`**: Use `left < right` for this problem
2. **Comparing with left**: Less intuitive, can work but tricky
3. **Handling no rotation**: Works correctly, returns first element

## With Duplicates

```cpp
if (nums[mid] == nums[right]) {
    right--;  // Can't determine, shrink safely
}
```

Worst case becomes O(n) with all duplicates.

## Interview Discussion Points

1. **Why compare mid with right?**
   - Comparing with left is ambiguous
   - Right comparison tells us definitively which half has pivot
   - Example: [3,4,5,1,2] - mid=5 > right=2 → pivot is right

2. **Why `left < right` not `<=`?**
   - Converges to single element
   - That element IS the minimum
   - No need to process further

3. **Follow-up: what if duplicates?**
   - When nums[mid] == nums[right], can't determine side
   - Shrink with `right--`
   - Worst case becomes O(n)

4. **Connection to Search in Rotated?**
   - Can use findMin first, then binary search
   - Or combine into single modified search

## C++11 Specific Notes

```cpp
#include <vector>

int findMin(std::vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;  // Overflow-safe

        if (nums[mid] > nums[right]) {
            left = mid + 1;   // Minimum is in right half
        } else {
            right = mid;      // Minimum is at mid or left of mid
        }
    }

    return nums[left];  // left == right, that's the minimum
}

// Note: std::min_element is O(n), binary search is O(log n)
// Don't use: *std::min_element(nums.begin(), nums.end());
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Container** | `std::vector<int>` | O(1) random access |
| **Midpoint** | Manual calculation | Overflow-safe |
| **Comparison** | Standard `>` | Compare mid with right |

**Binary search pattern:** Compare mid with RIGHT endpoint to determine which half contains the pivot.

## Related Problems

- Search in Rotated Sorted Array
- Find Minimum in Rotated Sorted Array II (duplicates)
