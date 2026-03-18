# Permutations II - Solution

## The Core Insight

With duplicates, naive backtracking generates duplicate permutations. For `[1,1,2]`:
- Placing 1 at position 0 (using first 1)
- Placing 1 at position 0 (using second 1)

Both produce the same result. We need to **canonicalize** which duplicate we use first.

## The Solution: Sort + Skip

**Strategy**: Among duplicate elements, always use them in their original (sorted) order.

**Implementation**:
1. Sort the array (brings duplicates together)
2. When choosing an element, skip if:
   - It equals the previous element, AND
   - The previous element wasn't used

This ensures: for duplicates at positions i-1 and i, we use i only if i-1 is already in the permutation.

## Algorithm

```
1. Sort nums
2. backtrack(current, used):
   IF current.length == n:
       Record current
       RETURN
   FOR i = 0 to n-1:
       IF used[i]: CONTINUE
       IF i > 0 AND nums[i] == nums[i-1] AND NOT used[i-1]: CONTINUE  // Key line
       used[i] = true
       current.append(nums[i])
       backtrack(current, used)
       current.pop()
       used[i] = false
```

## Walkthrough

```
nums = [1, 1, 2] (already sorted)
Let's call them 1a (index 0), 1b (index 1), 2 (index 2)

backtrack([], [F,F,F]):
├── i=0: 1a, no skip condition
│   used=[T,F,F], current=[1a]
│   ├── i=0: skip (used)
│   ├── i=1: 1b, check: nums[1]==nums[0] && !used[0]? → 1==1 && !T = false
│   │         → DON'T skip (1a IS used)
│   │   used=[T,T,F], current=[1a,1b]
│   │   └── i=2: 2
│   │       Record [1,1,2] ✓
│   └── i=2: 2
│       used=[T,F,T], current=[1a,2]
│       ├── i=1: 1b, check: !used[0]? → !T = false → DON'T skip
│       │   Record [1,2,1] ✓
│
├── i=1: 1b, check: nums[1]==nums[0] && !used[0]? → 1==1 && !F = true
│         → SKIP! (1a not used, can't use 1b first)
│
└── i=2: 2
    used=[F,F,T], current=[2]
    ├── i=0: 1a
    │   used=[T,F,T], current=[2,1a]
    │   └── i=1: 1b, !used[0]? → !T = false → DON'T skip
    │       Record [2,1,1] ✓
    └── i=1: 1b, check: !used[0]? → !F = true → SKIP!

Final: [[1,1,2], [1,2,1], [2,1,1]] - 3 unique permutations
```

## Why `!used[i-1]` Works

Think of it as enforcing an order among duplicates:

- If `!used[i-1]` (previous duplicate NOT used) and we try to use `nums[i]`, we're trying to use the SECOND duplicate BEFORE the FIRST
- This would create the same permutation later when we use them in correct order
- So we skip now

Alternatively: "The only way to use nums[i] is if nums[i-1] is already in the permutation."

### Why This Produces Exactly One Representative Per Equivalence Class

Two permutations are "equivalent" if they differ only in which physical copy of a duplicate
occupies each position. For example, with `[1a, 1b, 2]`:
- `[1a, 1b, 2]` and `[1b, 1a, 2]` are equivalent (same values at each position)

The `!used[i-1]` rule enforces a **canonical form**: among all equivalent permutations, we
generate only the one where duplicate copies appear in their sorted (original array) order.

**Proof sketch:**
1. **At most one representative**: The rule forces `1a` before `1b` in every generated
   permutation. For k copies of the same value, there are k! orderings of those copies.
   The rule selects exactly one ordering (the sorted one), so duplicates are eliminated.

2. **At least one representative**: For every distinct value sequence, there exists exactly
   one assignment of physical copies that respects the sorted order. The rule permits this
   assignment. So no valid distinct permutation is missed.

This is a general technique. Whenever you have k interchangeable items and want to avoid
counting rearrangements of identical items, impose an arbitrary total order on them and
only generate arrangements that respect that order. Sorting + `!used[i-1]` is the
implementation of this principle.

## Complexity

**Time: O(n * n!)**
- Worst case (all unique): standard permutation count
- With k duplicates of same element: actual count is n!/k!
- Still need to explore, but prune heavily

**Space: O(n)**
- Same as Permutations I

## Alternative: HashSet Approach

```cpp
void backtrack(vector<int>& current, vector<bool>& used) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    unordered_set<int> seen_at_level;  // Elements tried at this position

    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;
        if (seen_at_level.count(nums[i])) continue;  // Skip same VALUE

        seen_at_level.insert(nums[i]);
        used[i] = true;
        current.push_back(nums[i]);
        backtrack(current, used);
        current.pop_back();
        used[i] = false;
    }
}
```

This doesn't require sorting but uses extra space per recursion level.

## Edge Cases

1. **All same**: `[1,1,1]` → `[[1,1,1]]` (one permutation)
2. **All unique**: Same as Permutations I
3. **Two duplicates**: `[1,1]` → `[[1,1]]`
