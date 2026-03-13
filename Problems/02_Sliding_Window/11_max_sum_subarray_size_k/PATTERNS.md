# Patterns to Recognize - Max Sum Subarray of Size K

## Pattern Category
**Fixed-Size Sliding Window**

## Recognition Triggers

1. **"Subarray of size K"** - Fixed window size
2. **"Maximum/minimum sum"** - Aggregate over window
3. **"Contiguous elements"** - Sliding window, not subsequence

## Fixed Window Template

```cpp
// Initialize: sum of first k elements
int windowSum = 0;
for (int i = 0; i < k; i++) {
    windowSum += nums[i];
}
int maxSum = windowSum;

// Slide: add new element, remove old element
for (int i = k; i < n; i++) {
    windowSum += nums[i];        // Add new (right side)
    windowSum -= nums[i - k];    // Remove old (left side)
    maxSum = max(maxSum, windowSum);
}
```

## Why O(n)?

- Initial sum: O(k)
- Sliding: n-k iterations, each O(1)
- Total: O(n)

## Fixed vs Variable Window

| Fixed Window | Variable Window |
|--------------|-----------------|
| Window size given | Window size varies |
| Slide by 1 each step | Expand/contract based on condition |
| Example: Max sum of size K | Example: Longest substring without repeat |

## Variations

1. **Average of size K**: Same, just divide by k at end
2. **Max product of size K**: Watch for zeros and negatives
3. **First negative in window of size K**: Use deque

## Common Mistakes

1. **Not handling k > n**: Should return sum of all elements or error
2. **Off-by-one in loop**: `i = k` to `n-1`, remove `nums[i-k]`
3. **Integer overflow**: Use long long for large sums
