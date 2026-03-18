# Patterns to Recognize - Combination Sum II

## Pattern Category
**Bounded Selection Backtracking + Duplicate Elimination**

## Recognition Triggers

1. **"Find all combinations"** - Backtracking enumeration
2. **"Each element used once"** - Bounded selection (not unbounded)
3. **"Unique combinations"** - Duplicate handling required
4. **"Sum to target"** - Pruning opportunity when sum exceeds target

## Core Backtracking Template

```cpp
void backtrack(int start, int target, vector<int>& path) {
    if (target == 0) {
        result.push_back(path);
        return;
    }

    for (int i = start; i < n; i++) {
        // DUPLICATE SKIP: same value at same recursion level
        if (i > start && candidates[i] == candidates[i-1]) continue;

        // PRUNING: sorted array means all subsequent are larger
        if (candidates[i] > target) break;

        path.push_back(candidates[i]);
        backtrack(i + 1, target - candidates[i], path);  // i+1 not i
        path.pop_back();
    }
}
```

## Duplicate Handling: The Mental Model

```
Sorted: [1, 1, 2, 5, 6, 7]
Target: 8

Level 0: Try 1 (first), try 1 (second - SKIP!), try 2, try 5, ...

Why skip second 1 at same level?
- First 1 already explored all combinations starting with 1
- Including [1,1,6] by going deeper (second 1 is valid IN the branch)
- Second 1 at same level would duplicate those combinations

Key: i > start means "not the first choice at this level"
     candidates[i] == candidates[i-1] means "same as previous"
```

## Bounded vs Unbounded Selection

| Aspect | Combination Sum I | Combination Sum II |
|--------|-------------------|---------------------|
| Element reuse | Unlimited | Once per element |
| Duplicate input | No duplicates | May have duplicates |
| Recursion call | `backtrack(i, ...)` | `backtrack(i+1, ...)` |
| Skip logic | Not needed | `if (i > start && same)` |

## Pruning Strategies

1. **Sort first**: Enables early termination
2. **Break on overshoot**: `if (candidates[i] > target) break;`
3. **Skip duplicates**: `if (i > start && candidates[i] == candidates[i-1]) continue;`

## Common Mistakes

1. **Using `i >= start` instead of `i > start`**: Wrong duplicate logic
2. **Using `continue` instead of `break`**: Misses pruning opportunity
3. **Forgetting to sort**: Duplicate logic fails
4. **Using `i` instead of `i+1`**: Allows element reuse

## Related Problems

- Combination Sum (unbounded selection)
- Combination Sum III (fixed k elements, 1-9)
- Subsets II (all subsets with duplicates)
- Permutations II (permutations with duplicates)
