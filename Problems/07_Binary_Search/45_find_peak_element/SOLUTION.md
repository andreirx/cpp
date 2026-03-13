# Find Peak Element - Solution

## The Core Insight

A peak exists because `nums[-1] = nums[n] = -∞`. Walk toward higher ground using binary search - the rising direction guarantees a peak.

## Why Binary Search Works

At any index mid:
- If `nums[mid] < nums[mid + 1]`: peak exists on the right
- If `nums[mid] > nums[mid + 1]`: peak exists on the left (including mid)

We always move toward higher elements, which must lead to a peak.

## Approach: Binary Search

### Algorithm Steps

```
1. left = 0, right = n - 1
2. While left < right:
   a. mid = (left + right) / 2
   b. If nums[mid] < nums[mid + 1]:
      left = mid + 1  // Peak is on right
   c. Else:
      right = mid     // Peak is at mid or left
3. Return left
```

### Walkthrough Example

```
nums = [1, 2, 1, 3, 5, 6, 4]

left=0, right=6, mid=3
  nums[3]=3 < nums[4]=5 → left = 4

left=4, right=6, mid=5
  nums[5]=6 > nums[6]=4 → right = 5

left=4, right=5, mid=4
  nums[4]=5 < nums[5]=6 → left = 5

left=5, right=5 → return 5

Peak at index 5, value 6. ✓
```

## Why This Always Finds A Peak

```
Consider nums = [1, 2, 3, 1]

     3
    /\
   2  \1
  /
 1

Starting anywhere:
- If going uphill, continue that direction
- Eventually reach a point that's higher than both neighbors

The boundary condition (nums[-1] = nums[n] = -∞) ensures
we can't "walk off" the array - must find local maximum.
```

## Complexity Analysis

**Time: O(log n)** - binary search

**Space: O(1)**

## Edge Cases

1. **Single element**: That element is the peak
2. **Two elements**: Larger one is peak
3. **Strictly increasing**: Last element is peak
4. **Strictly decreasing**: First element is peak
5. **Multiple peaks**: Find any one

## C++ Implementation

```cpp
int findPeakElement(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] < nums[mid + 1]) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return left;
}
```

## Why `left < right` Not `left <= right`?

When `left == right`, we've converged to the peak. Using `<=` would need an extra check to avoid comparing `nums[mid]` with `nums[mid+1]` when `mid+1` is out of bounds.

## Why Compare with mid+1 Not mid-1?

Either works, but mid+1 is cleaner because:
- `mid = (left + right) / 2` rounds down
- mid+1 always exists when left < right
- Avoids edge case when mid = 0

## Linear Solution (Simpler but O(n))

```cpp
int findPeakElement(vector<int>& nums) {
    for (int i = 0; i < nums.size() - 1; i++) {
        if (nums[i] > nums[i + 1]) {
            return i;  // First local maximum
        }
    }
    return nums.size() - 1;  // Strictly increasing
}
```

Valid but binary search is O(log n).
