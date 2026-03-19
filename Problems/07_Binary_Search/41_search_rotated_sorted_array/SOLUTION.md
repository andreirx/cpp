# Search in Rotated Sorted Array - Solution

## The Core Insight

A rotated sorted array has **one sorted half** at any binary search step. Determine which half is sorted, then check if target lies in that sorted range.

## Why Standard Binary Search Fails

```
[4, 5, 6, 7, 0, 1, 2], target = 0

mid = 3, nums[mid] = 7
Standard: 0 < 7, go left → WRONG (0 is on the right)
```

## Approach: Modified Binary Search

### Key Observation

After rotation, at least one half [left, mid] or [mid, right] is sorted.

### Algorithm Steps

```
1. left = 0, right = n - 1
2. While left <= right:
   a. mid = (left + right) / 2
   b. If nums[mid] == target: return mid

   c. If nums[left] <= nums[mid]:  // Left half sorted
      If nums[left] <= target < nums[mid]:
        right = mid - 1
      Else:
        left = mid + 1

   d. Else:  // Right half sorted
      If nums[mid] < target <= nums[right]:
        left = mid + 1
      Else:
        right = mid - 1

3. Return -1
```

### Walkthrough Example

```
nums = [4, 5, 6, 7, 0, 1, 2], target = 0

left=0, right=6, mid=3, nums[mid]=7
  nums[0]=4 <= nums[3]=7 → left half sorted
  Is 4 <= 0 < 7? No
  → left = 4

left=4, right=6, mid=5, nums[mid]=1
  nums[4]=0 <= nums[5]=1? Yes → left half sorted
  Is 0 <= 0 < 1? Yes
  → right = 4

left=4, right=4, mid=4, nums[mid]=0
  0 == target → return 4
```

## Complexity Analysis

**Time: O(log n)** - binary search

**Space: O(1)**

## Why `nums[left] <= nums[mid]`?

Using `<=` (not `<`) handles the case where left == mid (two elements left).

```
[3, 1], target = 1
left=0, right=1, mid=0
nums[0]=3 <= nums[0]=3 → left "half" is sorted (just one element)
Is 3 <= 1 < 3? No → left = 1
Find target at index 1
```

## Edge Cases

1. **Not rotated**: [1,2,3,4,5] → works as normal binary search
2. **Single element**: [1] → check if equals target
3. **Two elements**: [2,1] → handle both halves correctly
4. **Target not found**: Return -1
5. **Rotation at every position**: All covered by the algorithm

## Common Mistake

Incorrect boundary checks:

```cpp
// WRONG
if (nums[left] < target && target < nums[mid])

// CORRECT
if (nums[left] <= target && target < nums[mid])
```

Target could equal boundary values.

## Why `left + (right - left) / 2` Instead of `(left + right) / 2`?

Both compute the midpoint, but `(left + right)` can overflow a 32-bit integer:

```
left  = 2,000,000,000
right = 2,000,000,000
left + right = 4,000,000,000 → overflows int (max 2,147,483,647)
                              → becomes negative → wrong index
```

`left + (right - left) / 2` avoids this: `right - left` is always ≤ right, which
fits in an int. The result is mathematically identical. This applies to every binary
search in this category and throughout the problem set.

In C++, `(left + right)` with unsigned types wraps around modulo 2^32 and the
division still gives the correct answer. But with signed integers (the common case),
overflow is **undefined behavior** — the compiler can do anything, not just wrap.

## C++ Implementation

```cpp
int search(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) return mid;

        if (nums[left] <= nums[mid]) {
            if (nums[left] <= target && target < nums[mid]) {
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        } else {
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

## Variant: With Duplicates

If array contains duplicates, worst case becomes O(n):

```cpp
// When nums[left] == nums[mid] == nums[right]
// Can't determine which half is sorted
// Must shrink: left++
```

## Visual Explanation

```
Original: [0, 1, 2, 4, 5, 6, 7]
Rotated:  [4, 5, 6, 7, 0, 1, 2]
               ↑
              pivot

At any mid:
- If mid > left value: left half sorted
- Otherwise: right half sorted

Then check if target falls in the sorted half.
```
