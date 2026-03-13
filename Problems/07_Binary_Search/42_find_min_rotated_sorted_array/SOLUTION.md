# Find Minimum in Rotated Sorted Array - Solution

## The Core Insight

The minimum is at the **rotation point** - where the array "drops" from large to small. Use binary search to find where nums[mid] > nums[mid+1].

## Approach: Binary Search for Drop Point

### Key Observation

- If `nums[mid] > nums[right]`: minimum is in right half
- If `nums[mid] < nums[right]`: minimum is in left half (including mid)
- If `nums[mid] == nums[right]`: can't determine (only with duplicates)

### Algorithm Steps

```
1. left = 0, right = n - 1
2. While left < right:
   a. mid = (left + right) / 2
   b. If nums[mid] > nums[right]:
      left = mid + 1  // Min is after mid
   c. Else:
      right = mid     // Min is at mid or before
3. Return nums[left]
```

### Walkthrough Example

```
nums = [4, 5, 6, 7, 0, 1, 2]

left=0, right=6, mid=3
  nums[3]=7 > nums[6]=2 → left = 4

left=4, right=6, mid=5
  nums[5]=1 < nums[6]=2 → right = 5

left=4, right=5, mid=4
  nums[4]=0 < nums[5]=1 → right = 4

left=4, right=4 → exit loop
Return nums[4] = 0
```

## Why Compare with nums[right]?

Comparing with nums[left] doesn't work reliably:

```
nums = [2, 1]
left=0, right=1, mid=0
nums[0]=2 > nums[0]=2? No → doesn't help

But nums[0]=2 > nums[1]=1? Yes → left = 1 → correct!
```

## Complexity Analysis

**Time: O(log n)**

**Space: O(1)**

## Edge Cases

1. **Not rotated**: [1,2,3,4] → minimum is first element
2. **Single element**: [1] → return that element
3. **Two elements**: [2,1] → return smaller
4. **Fully rotated (n times)**: Same as not rotated

## Variant: With Duplicates

When `nums[mid] == nums[right]`, we can't determine direction.
Solution: `right--` (shrink by one)

```cpp
while (left < right) {
    int mid = left + (right - left) / 2;
    if (nums[mid] > nums[right]) {
        left = mid + 1;
    } else if (nums[mid] < nums[right]) {
        right = mid;
    } else {
        right--;  // Can't determine, shrink
    }
}
```

Worst case O(n) with many duplicates.

## C++ Implementation

```cpp
int findMin(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[right]) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return nums[left];
}
```

## Why `left < right` Not `left <= right`?

When `left == right`, we've found the minimum. Using `<=` would cause infinite loop since we never reduce the range to empty.

## Visual Explanation

```
[4, 5, 6, 7, 0, 1, 2]
          ↑
       rotation point

Binary search finds where the "drop" occurs:
- Left side: 4 < 5 < 6 < 7 (increasing)
- Drop: 7 → 0
- Right side: 0 < 1 < 2 (increasing)

Minimum is first element after the drop.
```

## Alternative: Find Pivot Point

Find where `nums[i] > nums[i+1]`:

```cpp
for (int i = 0; i < n - 1; i++) {
    if (nums[i] > nums[i + 1]) {
        return nums[i + 1];
    }
}
return nums[0];  // Not rotated
```

This is O(n) - binary search is better.
