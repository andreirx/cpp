# Patterns to Recognize - Subsets II

## Pattern Category
**Subsets + Duplicate Elimination** - Combine include/exclude pattern with duplicate skipping.

## Recognition Triggers

1. **"Subsets" or "power set"** - Base subset problem
2. **"May contain duplicates"** - Need duplicate handling
3. **"Unique subsets"** - No duplicate results

## Mental Model: Why Skip Works

```
nums = [1, 2a, 2b] (sorted, subscripts distinguish duplicates)

WITHOUT duplicate handling:
  ├── [] → choose 1 → [1] → choose 2a → [1,2a] → choose 2b → [1,2a,2b]
  │                        │                  └── skip 2b → [1,2a]
  │                        └── skip 2a → [1] → choose 2b → [1,2b]  ← DUPLICATE of [1,2a]!
  ...

WITH duplicate handling (skip i if nums[i]==nums[i-1] and i > start):
  At any branch level, once we've tried a value, skip subsequent equal values.
  This ensures [1,2b] is never generated because [1,2a] already exists.
```

## The Skip Condition

```cpp
if (i > start && nums[i] == nums[i-1]) continue;
```

Breaking it down:
- `i > start`: Not the first choice at this recursion level
- `nums[i] == nums[i-1]`: Current equals previous
- Combined: "We already tried this value at this level, skip"

Difference from Permutations II:
- Permutations II: `i > 0 && !used[i-1]`
- Subsets II: `i > start`

Why? In subsets, we don't have a `used` array. Instead, `start` defines the boundary - we only consider elements from `start` onwards. If `i > start`, we've already tried elements before `i` at this level.

## Decision Tree with Pruning

```
nums = [1, 2, 2] (sorted)

                    []
                /   |   \
              [1]  [2]  [2]
                   2a    2b
                         SKIP!
        /   \        |
     [1,2] [1,2]   [2,2]
      2a    2b      2a,2b
            SKIP!    |
       |           [2,2,2]
    [1,2,2]          N/A
      2a,2b

Valid subsets: [], [1], [2], [1,2], [2,2], [1,2,2]
```

## Implementation Template

```cpp
void backtrack(int start, vector<int>& current) {
    result.push_back(current);  // Record every state

    for (int i = start; i < nums.size(); i++) {
        // DUPLICATE SKIP: Same value already tried at this level
        if (i > start && nums[i] == nums[i-1]) continue;

        current.push_back(nums[i]);
        backtrack(i + 1, current);
        current.pop_back();
    }
}
```

## Complexity Analysis

| Metric | Value | Reasoning |
|--------|-------|-----------|
| Time | O(n * 2^n) worst case | Duplicates reduce actual count |
| Space | O(n) | Recursion depth |

With all duplicates: [1,1,1] → only n+1 subsets: [], [1], [1,1], [1,1,1]

## Common Mistakes

1. **Forgetting to sort**: Duplicates must be adjacent for detection
2. **Using `i > 0` instead of `i > start`**: Wrong boundary for skip check
3. **Using `used` array unnecessarily**: Subsets don't need it

## Related Problems

- Subsets I (LC 78) - No duplicates
- Permutations II (LC 47) - Same duplicate pattern, different base
- Combination Sum II (LC 40) - Subsets with target sum
- 3Sum (LC 15) - Uses similar duplicate skipping

## C++11 Specific Notes

```cpp
// Sort first (required!)
std::sort(nums.begin(), nums.end());

// The skip condition
if (i > start && nums[i] == nums[i-1]) continue;

// Or using iterators (less common)
auto it = nums.begin() + start;
```
