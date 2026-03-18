# Combination Sum - Solution

## The Core Insight

Two key differences from standard subsets:

1. **Elements can be reused**: Pass `i` (not `i+1`) in recursive call
2. **Target constraint**: Track remaining sum, stop when zero or negative

The `start` parameter still prevents duplicates: [2,3] and [3,2] are same combination.

## Approach: Backtracking with Unbounded Selection

### Why It Works

At each recursion level, we choose how many of the current candidate to include (0, 1, 2, ...). By passing `i` instead of `i+1`, we allow picking the same candidate again.

The `remaining` parameter tracks how much more we need. When it hits 0, we found a valid combination. When negative, we overshot.

### Algorithm

```
backtrack(start, remaining, current):
    IF remaining == 0:
        Record current
        RETURN
    IF remaining < 0:
        RETURN  // Overshot

    FOR i = start to n-1:
        current.append(candidates[i])
        backtrack(i, remaining - candidates[i], current)  // i, not i+1!
        current.pop()
```

### Walkthrough

```
candidates = [2, 3, 6, 7], target = 7

backtrack(0, 7, []):
├── i=0: add 2 → backtrack(0, 5, [2])
│   ├── i=0: add 2 → backtrack(0, 3, [2,2])
│   │   ├── i=0: add 2 → backtrack(0, 1, [2,2,2])
│   │   │   ├── i=0: add 2 → remaining=-1 → STOP
│   │   │   ├── i=1: add 3 → remaining=-2 → STOP
│   │   │   └── ... all too big
│   │   └── i=1: add 3 → backtrack(1, 0, [2,2,3])
│   │       └── remaining==0 → FOUND [2,2,3]!
│   ├── i=1: add 3 → backtrack(1, 2, [2,3])
│   │   └── ... nothing works
│   └── ...
├── i=1: add 3 → backtrack(1, 4, [3])
│   └── ... nothing sums to 7
├── i=2: add 6 → backtrack(2, 1, [6])
│   └── ... nothing works
└── i=3: add 7 → backtrack(3, 0, [7])
    └── remaining==0 → FOUND [7]!

Result: [[2,2,3], [7]]
```

## Understanding `i` vs `i+1`

```cpp
// Subsets/Combinations (use each element at most once):
backtrack(i + 1, ...);  // Next call considers elements AFTER i

// Combination Sum (can reuse):
backtrack(i, ...);      // Next call can still use element i
```

The difference:
- `i+1`: Element i is "consumed", move on
- `i`: Element i is still available for next choice

## Optimization: Sort + Early Termination

```cpp
sort(candidates.begin(), candidates.end());

void backtrack(int start, int remaining, vector<int>& current) {
    if (remaining == 0) {
        result.push_back(current);
        return;
    }

    for (int i = start; i < candidates.size(); i++) {
        // PRUNING: If current candidate is too big, all subsequent are too
        if (candidates[i] > remaining) break;

        current.push_back(candidates[i]);
        backtrack(i, remaining - candidates[i], current);
        current.pop_back();
    }
}
```

With sorted candidates, once we find one too large, all remaining are also too large. This prunes significantly.

## Complexity

**Time: O(N^(T/M))**
- N = number of candidates
- T = target
- M = minimum candidate value
- Maximum depth is T/M (using smallest candidate)
- Branching factor is N

**Space: O(T/M)**
- Recursion depth
- Current combination vector

## Connection to Dynamic Programming

This problem can also be solved with DP (coin change variant):

```cpp
// dp[i] = list of all ways to make sum i
vector<vector<vector<int>>> dp(target + 1);
dp[0] = {{}};

for (int sum = 1; sum <= target; sum++) {
    for (int c : candidates) {
        if (sum >= c) {
            for (auto& combo : dp[sum - c]) {
                if (combo.empty() || combo.back() <= c) {
                    auto newCombo = combo;
                    newCombo.push_back(c);
                    dp[sum].push_back(newCombo);
                }
            }
        }
    }
}
return dp[target];
```

Backtracking is often clearer for generating all solutions; DP is better for counting or finding one solution.

## Edge Cases

1. **No solution**: `[2], target=1` → `[]`
2. **Single candidate works**: `[7], target=7` → `[[7]]`
3. **Multiple uses needed**: `[2], target=4` → `[[2,2]]`
