# Patterns to Recognize - Find Peak Element

## Pattern Category
**Binary Search with Gradient**

## Recognition Triggers

1. **"Peak element"** - Greater than neighbors
2. **"O(log n)"** - Binary search
3. **"nums[-1] = nums[n] = -∞"** - Boundaries guaranteed

## Key Insight

Always move toward the higher neighbor.
Since boundaries are -∞, a peak is guaranteed to exist.

## The Template

```cpp
int findPeakElement(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] > nums[mid + 1]) {
            // Descending, peak on left (including mid)
            right = mid;
        } else {
            // Ascending, peak on right
            left = mid + 1;
        }
    }

    return left;
}
```

## Why This Works

```
Ascending at mid → peak must be to the right
Descending at mid → peak is at mid or left

Since nums[-1] = -∞ and nums[n] = -∞,
following the gradient always leads to a peak.
```

## Visual Example

```
[1, 2, 3, 1]

mid=1, nums[1]=2 < nums[2]=3
  → ascending, go right

mid=2, nums[2]=3 > nums[3]=1
  → descending, stay left of here

Answer: index 2 (value 3)
```

## Time & Space Complexity

- Time: O(log n)
- Space: O(1)

## Multiple Peaks?

Problem asks for ANY peak, not all peaks.
This algorithm finds one valid peak.

## Common Mistakes

1. **Accessing nums[mid+1]**: Make sure mid+1 < n
2. **Using `left <= right`**: Use `left < right` for this pattern
3. **Returning wrong index**: Return left (or right, they're equal)

## Variation: Find All Peaks

Need O(n) scan for all peaks:
```cpp
for (int i = 0; i < n; i++) {
    bool leftOk = (i == 0) || nums[i] > nums[i-1];
    bool rightOk = (i == n-1) || nums[i] > nums[i+1];
    if (leftOk && rightOk) peaks.push_back(i);
}
```

## Related Problems

- Peak Index in Mountain Array
- Find in Mountain Array
- Longest Mountain in Array
