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

## What is Backtracking?

Backtracking is DFS on an **implicit graph**. The graph is a **decision tree** — a tree where:

- Each **node** represents a partial solution (the choices made so far)
- Each **edge** represents making one additional choice
- Each **leaf** represents either a complete solution or a dead end

The tree is "implicit" because it is never built in memory. The recursion stack IS the path
from root to current node. When we return from a recursive call, we move back up the tree —
this is the "backtracking" step.

### The Choose-Explore-Unchoose Pattern

Every backtracking algorithm has the same three-phase structure:

```
1. CHOOSE:    Make a decision (add element, place queen, pick letter)
2. EXPLORE:   Recurse to make the next decision
3. UNCHOOSE:  Undo the decision (restore state to what it was before)
```

Why "unchoose"? Because after exploring all subtrees rooted at our choice, we need to try
different choices from the same parent state. If we don't undo, the state is contaminated by
the previous exploration.

```cpp
// The universal backtracking pattern:
for (each possible choice c) {
    make_choice(c);           // Modify state
    backtrack(next_state);    // Explore subtree
    undo_choice(c);           // Restore state
}
```

This pattern appears in every problem in this category:
- Permutations: `used[i] = true` / `used[i] = false`
- Subsets: `push_back(nums[i])` / `pop_back()`
- N-Queens: `placeQueen(row, col)` / `removeQueen(row, col)`
- Word Search: `board[r][c] = '#'` / `board[r][c] = temp`

### Why This is Exhaustive

The decision tree has finite depth (bounded by problem size) and finite branching (bounded by
number of choices per step). DFS visits every node in a finite tree. Therefore, backtracking
visits every possible combination of decisions.

The traversal is exhaustive because:
1. At each node, the loop iterates over ALL valid choices
2. Each choice leads to a recursive call that explores the entire subtree below it
3. After exploring, the choice is undone, and the next choice is tried
4. No valid path is skipped

### Pruning: Skipping Invalid Subtrees

Raw backtracking explores every path. **Pruning** cuts off entire subtrees by checking
constraints before recursing:

```cpp
for (each possible choice c) {
    if (!is_valid(c)) continue;    // PRUNE: skip this entire subtree
    make_choice(c);
    backtrack(next_state);
    undo_choice(c);
}
```

Pruning does not change correctness — it only skips subtrees that would never produce valid
solutions. The earlier you prune, the more branches you eliminate:
- N-Queens (problem 96): prunes via column/diagonal conflict checks
- Combination Sum (problem 93): prunes via sorted candidates exceeding remaining target
- Permutations II (problem 90): prunes via duplicate detection

### Backtracking vs DFS on Explicit Graphs

They are the same algorithm applied to different graph types:

| Aspect | DFS (explicit graph) | Backtracking (implicit tree) |
|---|---|---|
| Graph | Built in memory (adjacency list) | Never built; defined by choices |
| Visited tracking | Permanent (mark and never revisit) | Temporary (mark then unmark) |
| Goal | Visit all reachable nodes | Find all valid complete solutions |
| State management | None (graph is immutable) | Choose / unchoose at each step |

Word Search (problem 97) bridges both: backtracking on a physical grid (explicit structure)
with implicit path decisions (implicit tree of letter sequences).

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
