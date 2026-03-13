# Maximum Sum Subarray of Size K - Solution

## The Core Insight

Fixed-size window problem. Instead of recalculating sum for each window (O(k) per window), **slide** the window: subtract the leaving element, add the entering element.

## Approach: Fixed-Size Sliding Window

### Why It Works

```
Window at position i:   [a, b, c, d, e]
Window at position i+1:    [b, c, d, e, f]

Sum change: sum_new = sum_old - a + f
```

Only two operations regardless of window size.

### Algorithm Steps

```
1. Calculate sum of first K elements
2. maxSum = currentSum
3. For i from K to n-1:
   a. currentSum = currentSum - nums[i-K] + nums[i]
   b. maxSum = max(maxSum, currentSum)
4. Return maxSum
```

### Walkthrough Example

```
nums = [2, 1, 5, 1, 3, 2], k = 3

Initial window [2, 1, 5]: sum = 8, maxSum = 8

i=3: slide out 2, slide in 1 → sum = 8 - 2 + 1 = 7, maxSum = 8
     window: [1, 5, 1]

i=4: slide out 1, slide in 3 → sum = 7 - 1 + 3 = 9, maxSum = 9
     window: [5, 1, 3]

i=5: slide out 5, slide in 2 → sum = 9 - 5 + 2 = 6, maxSum = 9
     window: [1, 3, 2]

Final: maxSum = 9
```

## Complexity Analysis

**Time: O(n)**
- Initial sum: O(k)
- Sliding: O(n - k)
- Total: O(n)

**Space: O(1)**
- Only sum variables, no additional storage

## Comparison with Naive Approach

```
Naive: For each starting position, sum K elements
       O(n × k) time

Sliding: Reuse previous sum, adjust by 2 elements
         O(n) time
```

For large K, sliding window is dramatically faster.

## Visualization

```
Array: [2, 1, 5, 1, 3, 2]
        ──────              Window 1: sum = 8
           ──────           Window 2: sum = 7  (8 - 2 + 1)
              ──────        Window 3: sum = 9  (7 - 1 + 3)
                 ──────     Window 4: sum = 6  (9 - 5 + 2)
```

## Edge Cases

1. **k == n**: Only one window, return total sum
2. **k == 1**: Return max element
3. **Negative numbers**: Algorithm unchanged, works correctly
4. **k > n**: Invalid, handle as error or return 0/-1

## Variants

### Return Starting Index
```cpp
int maxStart = 0;
for (int i = k; i < n; i++) {
    currentSum = currentSum - nums[i-k] + nums[i];
    if (currentSum > maxSum) {
        maxSum = currentSum;
        maxStart = i - k + 1;
    }
}
```

### Return All Windows with Max Sum
```cpp
vector<int> maxStarts;
// ... track all indices achieving maxSum
```

### Average Instead of Sum
```cpp
double maxAvg = (double)currentSum / k;
// Same sliding logic, divide by k at comparison
```

## Why This Pattern is Fundamental

Fixed-size sliding window appears in:
- Moving averages (finance, signal processing)
- Rate limiting (requests per time window)
- DNA sequence analysis (k-mer counting)
- Image processing (convolution kernels)

The O(1) slide operation makes real-time processing feasible.
