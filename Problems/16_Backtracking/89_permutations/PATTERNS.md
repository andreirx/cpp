# Patterns to Recognize - Permutations

## Pattern Category
**State-Space Search with Backtracking** - Systematically explore all possible orderings by making choices and undoing them.

## Recognition Triggers

1. **"All permutations"** - Need every possible ordering
2. **"Order matters"** - Unlike combinations/subsets where {1,2} = {2,1}
3. **"Distinct elements"** - No duplicate handling needed (see Permutations II)
4. **"n! results"** - Factorial growth indicates permutation

## Mental Model

```
Decision Tree for [1,2,3]:

                    []
         /          |          \
       [1]         [2]         [3]
      /   \       /   \       /   \
   [1,2] [1,3] [2,1] [2,3] [3,1] [3,2]
     |     |     |     |     |     |
 [1,2,3][1,3,2][2,1,3][2,3,1][3,1,2][3,2,1]

Each path from root to leaf = one permutation
```

## The Backtracking Template

```cpp
void backtrack(vector<int>& current, vector<bool>& used,
               vector<int>& nums, vector<vector<int>>& result) {
    // BASE CASE: permutation complete
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    // TRY EACH UNUSED ELEMENT
    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;  // Skip already-used elements

        // MAKE CHOICE
        used[i] = true;
        current.push_back(nums[i]);

        // RECURSE
        backtrack(current, used, nums, result);

        // UNDO CHOICE (BACKTRACK)
        current.pop_back();
        used[i] = false;
    }
}
```

## Key Data Structures

| Component | Data Structure | Purpose |
|-----------|---------------|---------|
| Current permutation | `vector<int>` | Building the current arrangement |
| Used tracking | `vector<bool>` | Track which elements are already used |
| Results | `vector<vector<int>>` | Collect all permutations |

## Complexity Analysis

| Metric | Value | Reasoning |
|--------|-------|-----------|
| Time | O(n * n!) | n! permutations, O(n) to copy each |
| Space | O(n) | Recursion depth + current permutation (excluding output) |

## Common Mistakes

1. **Forgetting to undo choice**: The backtrack step `used[i] = false` is essential
2. **Not copying result**: In C++, must copy or the reference changes
3. **Wrong base case**: Check `current.size() == nums.size()`, not empty

## Alternative Approaches

### Swap-based (In-place)
```cpp
void backtrack(vector<int>& nums, int start, vector<vector<int>>& result) {
    if (start == nums.size()) {
        result.push_back(nums);
        return;
    }
    for (int i = start; i < nums.size(); i++) {
        swap(nums[start], nums[i]);
        backtrack(nums, start + 1, result);
        swap(nums[start], nums[i]);  // Backtrack
    }
}
```
Advantage: No extra `used` array needed.

### STL next_permutation
```cpp
sort(nums.begin(), nums.end());
do {
    result.push_back(nums);
} while (next_permutation(nums.begin(), nums.end()));
```
Generates in lexicographic order. Works for duplicates too.

## Related Problems

- Permutations II (LC 47) - Handle duplicates
- Combinations (LC 77) - Order doesn't matter
- Subsets (LC 78) - Include/exclude pattern
- N-Queens (LC 51) - Constrained permutation

## C++11 Specific Notes

```cpp
// Vector initialization
vector<bool> used(n, false);  // n elements, all false

// Range-based for (not used here due to index tracking)
for (int i = 0; i < static_cast<int>(nums.size()); ++i)

// Move semantics (optional optimization)
result.push_back(std::move(current));  // Then clear current
```
