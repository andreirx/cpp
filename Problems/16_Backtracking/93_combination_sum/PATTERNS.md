# Patterns to Recognize - Combination Sum

## Pattern Category
**Backtracking with Unbounded Selection** - Elements can be reused multiple times.

## Recognition Triggers

1. **"Unlimited times"** or **"can reuse"** - Unbounded selection
2. **"Sum to target"** - Need running sum tracking
3. **"Unique combinations"** - Use `start` parameter
4. **"Distinct candidates"** - No duplicate handling needed

## Mental Model

```
Decision Tree for candidates=[2,3], target=5:

                       [] (remaining=5)
                    /           \
            include 2          skip to 3
               /                    \
         [2] (rem=3)            [3] (rem=2)
         /        \                  \
    include 2   skip to 3        include 3
       /            \                  \
  [2,2] (rem=1)  [2,3] (rem=0)   [3,3] (rem=-1)
      |            FOUND!            STOP!
   include 2
      |
  [2,2,2] (rem=-1)
     STOP!

Results: [[2,3]]... wait, also [2,2] won't work.
Actually: [2,2,2]? No, 2+2+2=6>5. Let me redo.

For target=5:
- [2,2,2] = 6 > 5, stopped earlier
- [2,3] = 5, FOUND!
- [3,2] = never generated (start prevents going back)
- [3,3] = 6 > 5, stopped

Result: [[2,3]] for target=5
```

## The Backtracking Template

```cpp
void backtrack(int start, int remaining, vector<int>& current) {
    // BASE CASE: Found valid combination
    if (remaining == 0) {
        result.push_back(current);
        return;
    }

    // BASE CASE: Overshot (optional pruning)
    if (remaining < 0) {
        return;
    }

    for (int i = start; i < candidates.size(); i++) {
        current.push_back(candidates[i]);
        // KEY: Pass 'i' (not i+1) to allow reuse
        backtrack(i, remaining - candidates[i], current);
        current.pop_back();
    }
}
```

## Comparison: Bounded vs Unbounded

| Aspect | Subsets/Combinations | Combination Sum |
|--------|---------------------|-----------------|
| Reuse elements? | No | Yes |
| Recursive call | `backtrack(i + 1, ...)` | `backtrack(i, ...)` |
| Result size | Fixed or variable | Variable (until sum met) |
| DP equivalent | 0/1 Knapsack | Unbounded Knapsack |

## Complexity Analysis

| Metric | Value | Reasoning |
|--------|-------|-----------|
| Time | O(n^(T/M)) | T=target, M=min candidate, n=candidates |
| Space | O(T/M) | Max recursion depth |

Hard to analyze precisely; depends on target and candidate values.

## Optimizations

### 1. Sort + Early Termination
```cpp
sort(candidates.begin(), candidates.end());
// ...
for (int i = start; i < candidates.size(); i++) {
    if (candidates[i] > remaining) break;  // No point trying larger values
    // ...
}
```

### 2. Track remaining instead of sum
```cpp
// Better: backtrack(start, remaining)
// Worse: backtrack(start, currentSum), then check if currentSum == target
```

## Common Mistakes

1. **Using `i+1` instead of `i`**: Prevents reuse, wrong for this problem
2. **Not using `start`**: Creates duplicates like [2,3] and [3,2]
3. **Forgetting base case**: Must check `remaining == 0`

## Related Problems

- Combination Sum II (LC 40) - Each element used at most once
- Combination Sum III (LC 216) - Fixed count of numbers
- Coin Change (LC 322) - Minimum coins, DP approach
- Unbounded Knapsack - Same pattern

## C++11 Specific Notes

```cpp
// Vector modification
current.push_back(val);
current.pop_back();

// Sorting for optimization
std::sort(candidates.begin(), candidates.end());

// Early termination with sorted array
if (candidates[i] > remaining) break;
```
