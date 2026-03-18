# Patterns to Recognize - Permutations II

## Pattern Category
**Backtracking with Duplicate Elimination** - Extend base backtracking with duplicate-skipping logic.

## Recognition Triggers

1. **"Contains duplicates"** - Input has repeated elements
2. **"Unique permutations"** - Output must not have duplicates
3. **"All possible"** - Still exhaustive search

## Mental Model: Why Sorting + Skipping Works

```
Input: [1a, 1b, 2]  (subscripts to distinguish)

WITHOUT duplicate handling:
  [1a,1b,2] and [1b,1a,2] are both generated - DUPLICATE!

WITH sorting + skipping:
  Sort: [1a, 1b, 2]
  Rule: Use 1b ONLY IF 1a is already used

  This forces a fixed order among duplicates:
  - 1a must come before 1b in any permutation
  - Eliminates [1b, 1a, 2] because when at position 0,
    we try 1a first, skip 1b (1a not used yet)
```

## The Duplicate-Skipping Condition

```cpp
// THE KEY LINE:
if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;
```

Breaking it down:
- `i > 0` - bounds check
- `nums[i] == nums[i-1]` - current is duplicate of previous
- `!used[i-1]` - previous duplicate is NOT in current permutation

Why `!used[i-1]` and not `used[i-1]`?

Think of it as: "Among duplicates, always pick the leftmost available one first."

If `used[i-1] == false` and we're considering `nums[i]`, we're trying to use the SECOND duplicate before the FIRST. Skip it.

## Decision Tree with Pruning

```
nums = [1, 1, 2] (sorted)

                    []
         /          |          \
      [1a]        [1b]         [2]
                (SKIP-1a
                not used)
      /   \                   /   \
   [1a,1b] [1a,2]          [2,1a] [2,1b]
                                  (SKIP)
     |       |               |
 [1a,1b,2] [1a,2,1b]     [2,1a,1b]

Result: [[1,1,2], [1,2,1], [2,1,1]] - 3 unique permutations
```

## Implementation Template

```cpp
void backtrack(vector<int>& current, vector<bool>& used) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;

        // DUPLICATE SKIP: Use duplicate only if previous duplicate is used
        if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;

        used[i] = true;
        current.push_back(nums[i]);
        backtrack(current, used);
        current.pop_back();
        used[i] = false;
    }
}
```

## Complexity Analysis

| Metric | Value | Reasoning |
|--------|-------|-----------|
| Time | O(n * n!) worst case | Duplicates reduce actual count |
| Space | O(n) | Recursion + current (excluding output) |

With many duplicates, actual permutation count is `n! / (k1! * k2! * ...)` where ki is count of ith unique element.

## Common Mistakes

1. **Forgetting to sort**: Duplicate detection requires adjacent duplicates
2. **Wrong skip condition**: `used[i-1]` vs `!used[i-1]` - both work but logic differs
3. **Sorting copy instead of original**: If nums is const, sort a copy

## Alternative Skip Condition

```cpp
// This ALSO works:
if (i > 0 && nums[i] == nums[i-1] && used[i-1]) continue;
```

Logic: "Don't use a duplicate if the previous one is ALREADY used."

Both are valid but prune at different points. The `!used[i-1]` version prunes earlier.

## Related Problems

- Permutations I (LC 46) - No duplicates
- Subsets II (LC 90) - Same duplicate pattern
- Combination Sum II (LC 40) - Same pattern
- N-Queens II (LC 52) - Different constraint type

## C++11 Specific Notes

```cpp
// Sort before backtracking
std::sort(nums.begin(), nums.end());

// Range-based for not ideal here (need index)
for (size_t i = 0; i < nums.size(); ++i)

// Alternative: use set to eliminate duplicates
set<vector<int>> unique_results;  // auto-dedup, but slower
```
