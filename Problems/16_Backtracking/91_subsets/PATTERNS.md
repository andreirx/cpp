# Patterns to Recognize - Subsets

## Pattern Category
**Include/Exclude Decision Tree** - Binary choice for each element.

## Recognition Triggers

1. **"All subsets"** or **"power set"**
2. **"Order doesn't matter"** - {1,2} = {2,1}, unlike permutations
3. **"2^n results"** - Power of 2 indicates subset problem
4. **"Select some elements"** - Not all, not ordered

## Mental Model

```
Include/Exclude Tree for [1,2,3]:

                        []
                     /      \
              include 1    exclude 1
                 /              \
              [1]               []
            /     \           /    \
      inc 2      exc 2    inc 2   exc 2
       /           \        /        \
    [1,2]         [1]     [2]        []
    /   \        /   \   /   \      /   \
 inc3  exc3  inc3 exc3 ...  ...   ...  ...
   |     |    |    |
[1,2,3][1,2][1,3] [1]   [2,3] [2] [3]  []

Each LEAF is a valid subset. Total: 2^3 = 8 leaves.
```

## Backtracking Template for Subsets

```cpp
void backtrack(int start, vector<int>& current) {
    // Record current state - every node is a valid subset
    result.push_back(current);

    // Try including each remaining element
    for (int i = start; i < nums.size(); i++) {
        current.push_back(nums[i]);      // Include
        backtrack(i + 1, current);        // Move to next element
        current.pop_back();               // Exclude (backtrack)
    }
}
```

Key insight: `start` parameter prevents revisiting earlier elements, avoiding duplicates like {2,1} when we already have {1,2}.

## Alternative: Iterative Approach

```cpp
vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result = {{}};  // Start with empty set

    for (int num : nums) {
        int n = result.size();
        for (int i = 0; i < n; i++) {
            vector<int> subset = result[i];
            subset.push_back(num);
            result.push_back(subset);
        }
    }
    return result;
}
```

For each new element, double the result set by copying all existing subsets and adding the element to the copies.

## Alternative: Bit Manipulation

```cpp
vector<vector<int>> subsets(vector<int>& nums) {
    int n = nums.size();
    int total = 1 << n;  // 2^n
    vector<vector<int>> result;

    for (int mask = 0; mask < total; mask++) {
        vector<int> subset;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                subset.push_back(nums[i]);
            }
        }
        result.push_back(subset);
    }
    return result;
}
```

Each integer from 0 to 2^n - 1 represents a subset. Bit i indicates whether nums[i] is included.

## Complexity Analysis

| Metric | Value | Reasoning |
|--------|-------|-----------|
| Time | O(n * 2^n) | 2^n subsets, O(n) to copy each |
| Space | O(n) | Recursion depth (excluding output) |

## Comparison: Subsets vs Permutations

| Aspect | Subsets | Permutations |
|--------|---------|--------------|
| Order matters? | No | Yes |
| Size of results | Variable (0 to n) | Fixed (n) |
| Count | 2^n | n! |
| Decision per element | Include/Exclude | Which position? |
| Start index needed? | Yes | No (use `used` array) |

## Common Mistakes

1. **Including duplicates**: Without `start` parameter, [1,2] and [2,1] both generated
2. **Recording only leaves**: Unlike permutations, ALL nodes are valid subsets
3. **Off-by-one in start**: Should be `start = i + 1`, not `start = i`

## Related Problems

- Subsets II (LC 90) - With duplicate handling
- Combinations (LC 77) - Fixed-size subsets
- Combination Sum (LC 39) - Subsets that sum to target
- Letter Combinations (LC 17) - Different elements per level

## C++11 Specific Notes

```cpp
// Bit operations
int mask = 1 << n;  // 2^n
if (mask & (1 << i))  // Check bit i

// Vector copy
vector<int> copy = original;  // Copy constructor

// Initializer list
result.push_back({});  // Add empty subset
```
