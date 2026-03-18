# Subsets II - Solution

## The Core Insight

Combine two techniques:
1. **Subsets base pattern**: Use `start` parameter, record every state
2. **Duplicate elimination**: Sort + skip same-level duplicates

The key is understanding "same level" - at each recursion level, we choose which element to include next. If we've already tried value X at this level, skip subsequent occurrences of X.

## Approach: Sort + Skip

### Why It Works

After sorting, duplicates are adjacent: `[1,2,2]`

At any recursion level, the loop tries elements from `start` to `n-1`. If `nums[i] == nums[i-1]` and `i > start`, we've already explored "include value X" at this level. Trying it again would create duplicate subsets.

### Algorithm

```
1. Sort nums
2. backtrack(start, current):
   Record current
   FOR i = start to n-1:
       IF i > start AND nums[i] == nums[i-1]: CONTINUE  // Skip same-level duplicate
       current.append(nums[i])
       backtrack(i + 1, current)
       current.pop()
```

### Walkthrough

```
nums = [1, 2, 2] (already sorted)
Let's call them 1, 2a (index 1), 2b (index 2)

backtrack(0, []):
├── Record []
├── i=0: include 1 → backtrack(1, [1])
│   ├── Record [1]
│   ├── i=1: include 2a → backtrack(2, [1,2])
│   │   ├── Record [1,2]
│   │   └── i=2: include 2b → backtrack(3, [1,2,2])
│   │       └── Record [1,2,2]
│   └── i=2: check: i(2) > start(1)? YES. nums[2]==nums[1]? YES (both are 2)
│            → SKIP 2b! (already tried value 2 at this level)
├── i=1: include 2a → backtrack(2, [2])
│   ├── Record [2]
│   └── i=2: include 2b → backtrack(3, [2,2])
│       └── Record [2,2]
└── i=2: check: i(2) > start(0)? YES. nums[2]==nums[1]? YES
         → SKIP 2b! (already tried value 2 at this level)

Result: [[], [1], [1,2], [1,2,2], [2], [2,2]] - 6 unique subsets
```

## Understanding the Skip Condition

```cpp
if (i > start && nums[i] == nums[i-1]) continue;
```

**Why `i > start`?**

`start` is the first index we consider at this recursion level. If `i == start`, this is the first element we're trying - no duplicate issue. If `i > start`, we've already tried earlier elements, so we check for value duplicates.

**Why not `i > 0`?**

`i > 0` would be too aggressive. Consider backtrack(1, [1]). Here start=1. When i=1, we should include 2a. But `i > 0` is true! We'd wrongly skip it if nums[1]==nums[0].

**Comparison with Permutations II:**

| Problem | Skip Condition | Why Different |
|---------|----------------|---------------|
| Permutations II | `i > 0 && nums[i]==nums[i-1] && !used[i-1]` | Has `used` array |
| Subsets II | `i > start && nums[i]==nums[i-1]` | Uses `start` instead |

## Complexity

**Time: O(n * 2^n)** worst case
- With all duplicates [1,1,1], only O(n) subsets generated
- Actual complexity depends on duplicate count

**Space: O(n)**
- Recursion depth
- Current subset

## Edge Cases

1. **All same**: `[1,1,1]` → `[[], [1], [1,1], [1,1,1]]`
2. **All unique**: Same as Subsets I
3. **Mixed**: `[1,2,2,3]` → proper handling at each level

## Alternative: HashSet Deduplication

```cpp
set<vector<int>> uniqueSubsets;

void backtrack(int start, vector<int>& current) {
    uniqueSubsets.insert(current);  // Set handles dedup
    for (int i = start; i < nums.size(); i++) {
        current.push_back(nums[i]);
        backtrack(i + 1, current);
        current.pop_back();
    }
}
```

This works but is less efficient - generates duplicates then filters.
