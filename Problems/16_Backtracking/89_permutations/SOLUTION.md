# Permutations - Solution

## The Core Insight

Generating permutations is equivalent to filling n positions, where at each position we can place any unused element. This naturally leads to a recursive structure:

```
Position 0: n choices
Position 1: n-1 choices (one element used)
Position 2: n-2 choices
...
Position n-1: 1 choice

Total: n * (n-1) * (n-2) * ... * 1 = n!
```

## Approach: Backtracking with Used Array

### Why It Works

We build permutations one element at a time. At each step:
1. Consider all elements
2. Skip those already used in current permutation
3. Add unused element, recurse, then remove it (backtrack)

The **backtrack step** is crucial: it undoes our choice so we can try other possibilities from the same state.

### Algorithm Steps

```
backtrack(current, used):
    IF current.length == n:
        Record current as valid permutation
        RETURN

    FOR i = 0 to n-1:
        IF used[i]: CONTINUE

        # Make choice
        used[i] = true
        current.append(nums[i])

        # Explore
        backtrack(current, used)

        # Undo choice
        current.pop()
        used[i] = false
```

### Walkthrough Example

```
nums = [1, 2, 3]

backtrack([], [F,F,F])
├── i=0: choose 1
│   backtrack([1], [T,F,F])
│   ├── i=0: skip (used)
│   ├── i=1: choose 2
│   │   backtrack([1,2], [T,T,F])
│   │   ├── i=0,1: skip
│   │   └── i=2: choose 3
│   │       backtrack([1,2,3], [T,T,T])
│   │       → COMPLETE! Record [1,2,3]
│   │       backtrack: remove 3
│   │   backtrack: remove 2
│   ├── i=2: choose 3
│   │   backtrack([1,3], [T,F,T])
│   │   └── i=1: choose 2
│   │       → COMPLETE! Record [1,3,2]
│   │   backtrack: remove 3
│   backtrack: remove 1
├── i=1: choose 2
│   ... generates [2,1,3], [2,3,1]
└── i=2: choose 3
    ... generates [3,1,2], [3,2,1]
```

## Complexity Analysis

**Time: O(n * n!)**
- n! permutations generated
- Each permutation requires O(n) to copy into result

**Space: O(n)**
- Recursion depth: exactly n levels
- `current` vector: at most n elements
- `used` array: n elements
- (Output space O(n * n!) not counted)

## Implementation Variants

### Variant 1: Used Array (Clearest)
```cpp
void backtrack(vector<int>& current, vector<bool>& used) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }
    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;
        used[i] = true;
        current.push_back(nums[i]);
        backtrack(current, used);
        current.pop_back();
        used[i] = false;
    }
}
```

### Variant 2: Swap-Based (In-Place)
```cpp
void backtrack(int start) {
    if (start == nums.size()) {
        result.push_back(nums);
        return;
    }
    for (int i = start; i < nums.size(); i++) {
        swap(nums[start], nums[i]);
        backtrack(start + 1);
        swap(nums[start], nums[i]);
    }
}
```
Advantage: No extra `used` array, modifies in-place.

### Variant 3: STL next_permutation
```cpp
sort(nums.begin(), nums.end());
do {
    result.push_back(nums);
} while (next_permutation(nums.begin(), nums.end()));
```
Generates lexicographically sorted permutations.

## Edge Cases

1. **Single element**: `[1]` → `[[1]]`
2. **Two elements**: `[1,2]` → `[[1,2], [2,1]]`
3. **Negative numbers**: Work identically

## Why Backtracking?

| Approach | Works? | Complexity |
|----------|--------|------------|
| Generate all and filter | Yes | Same, but wasteful |
| Backtracking | Yes | Generates only valid states |
| Dynamic Programming | Not natural | Permutations lack optimal substructure |

Backtracking is **the** pattern for exhaustive search with:
- Clear state representation
- Easy constraint checking
- Natural recursive structure
