# Combination Sum II - Solution

## The Core Insight

Two key observations:
1. **Bounded selection**: Each element used once means `backtrack(i+1, ...)` not `backtrack(i, ...)`
2. **Duplicate elimination**: Sort + skip when `i > start && candidates[i] == candidates[i-1]`

## Algorithm Steps

```
1. Sort candidates array
2. Call backtrack(0, target, [])

backtrack(start, remaining, path):
  If remaining == 0:
    - Add path to result
    - Return

  For i from start to n-1:
    - If i > start AND candidates[i] == candidates[i-1]: SKIP (duplicate)
    - If candidates[i] > remaining: BREAK (pruning, array is sorted)

    - path.push(candidates[i])
    - backtrack(i + 1, remaining - candidates[i], path)
    - path.pop()
```

## Walkthrough Example

```
candidates = [10, 1, 2, 7, 6, 1, 5], target = 8

After sort: [1, 1, 2, 5, 6, 7, 10]

backtrack(0, 8, [])
  i=0: pick 1 -> backtrack(1, 7, [1])
    i=1: pick 1 -> backtrack(2, 6, [1,1])
      i=2: pick 2 -> backtrack(3, 4, [1,1,2])
        i=3: pick 5 > 4, BREAK
      i=3: pick 5 -> backtrack(4, 1, [1,1,5])
        i=4: pick 6 > 1, BREAK
      i=4: pick 6 -> backtrack(5, 0, [1,1,6])
        remaining=0, ADD [1,1,6] to result
      i=5: pick 7 > 6, BREAK
    i=2: pick 2 -> backtrack(3, 5, [1,2])
      i=3: pick 5 -> backtrack(4, 0, [1,2,5])
        remaining=0, ADD [1,2,5] to result
      i=4: pick 6 > 5, BREAK
    i=5: pick 7 -> backtrack(6, 0, [1,7])
      remaining=0, ADD [1,7] to result
  i=1: SKIP (1 == 1 at same level)
  i=2: pick 2 -> backtrack(3, 6, [2])
    i=4: pick 6 -> backtrack(5, 0, [2,6])
      remaining=0, ADD [2,6] to result

Result: [[1,1,6], [1,2,5], [1,7], [2,6]]
```

## Why Skip `i > start && same`?

```
Array: [1, 1, 2]
Without skip:
  Level 0: pick arr[0]=1, explore all combos starting with 1
  Level 0: pick arr[1]=1, explore all combos starting with 1 (DUPLICATE!)

With skip:
  Level 0: pick arr[0]=1, explore all combos starting with 1
    Level 1: pick arr[1]=1 is VALID (different branch)
  Level 0: arr[1]=1, but i(1) > start(0) && arr[1]==arr[0], SKIP

Key: "i > start" means "not the first element we're trying at this level"
```

## Visual: Branch vs Level

```
                        []
                       /  \
                     [1]   [1]  <- SKIP second 1 at level 0
                    /   \
                 [1,1]  [1,2]   <- Second 1 is VALID in branch
```

## Complexity Analysis

**Time:** O(2^n) worst case
- Each element: include or exclude = 2 choices
- With pruning, often much faster in practice

**Space:** O(n)
- Recursion depth at most n
- Path storage at most n elements

## Duplicate Skip Pattern (Reusable)

This exact pattern appears in:
- Subsets II
- Permutations II
- 3Sum / 4Sum with duplicates

```cpp
sort(arr.begin(), arr.end());  // MUST sort first

for (int i = start; i < n; i++) {
    if (i > start && arr[i] == arr[i-1]) continue;  // Skip duplicate at same level
    // ... use arr[i]
}
```

## Alternative: Using Set for Dedup

```cpp
set<vector<int>> result_set;  // Auto-deduplicates

// No skip logic needed, but slower
// O(n * 2^n) for set insertions vs O(2^n) for skip logic
```

The skip logic is more efficient when duplicates are common.

## Edge Cases

1. **No solution**: Return empty array
2. **Single element = target**: Return [[element]]
3. **All duplicates**: [1,1,1,1], target=2 -> [[1,1]]
4. **Target > sum of all**: Return empty array
