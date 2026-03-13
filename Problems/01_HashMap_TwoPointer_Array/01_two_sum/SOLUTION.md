# Two Sum - Solution

## The Core Insight

For each number `x`, we need its complement `target - x`. Instead of searching the entire array for each element (O(n²)), we remember what we've seen.

## Approach: One-Pass HashMap

### Why It Works

As we iterate, we build a "memory" of values and their positions. For each new element:
- Either its complement was already seen (found in map) → return both indices
- Or we record this element for future lookups

The key observation: **if (a, b) is a valid pair, we'll find it when processing whichever comes second**.

### Algorithm Steps

```
1. Create empty map: value → index
2. For each index i, value nums[i]:
   a. Calculate complement = target - nums[i]
   b. If complement exists in map:
      - Return [map[complement], i]
   c. Otherwise:
      - Store nums[i] → i in map
3. No solution found (problem guarantees one exists)
```

### Walkthrough Example

```
nums = [2, 7, 11, 15], target = 9

i=0: nums[0]=2, complement=7, map={} → 7 not found, store {2:0}
i=1: nums[1]=7, complement=2, map={2:0} → 2 found at index 0!
Return [0, 1]
```

## Complexity Analysis

**Time: O(n)**
- Single pass through array
- HashMap lookup/insert: O(1) average

**Space: O(n)**
- HashMap stores up to n elements in worst case

## Edge Cases

1. **Same element twice**: `[3,3]` target=6 → Works because we check map BEFORE inserting
2. **Negative numbers**: `[-1,2,3]` target=2 → Works, complement = 2-(-1) = 3
3. **Zero**: `[0,4,3]` target=4 → Works, complement of 0 is target itself

## Alternative Approaches

### Brute Force - O(n²)
```
For each i:
  For each j > i:
    If nums[i] + nums[j] == target: return [i, j]
```
Simple but slow. Use when n is tiny or constraints prevent extra space.

### Sort + Two Pointers - O(n log n)
```
1. Create pairs of (value, original_index)
2. Sort by value
3. Two pointers from ends, move based on sum comparison
```
Better than brute force, but sorting loses original indices (need extra tracking).

## Why HashMap is Optimal

| Approach | Time | Space | Preserves Indices |
|----------|------|-------|-------------------|
| Brute Force | O(n²) | O(1) | Yes |
| Sort + Two Ptr | O(n log n) | O(n) | Needs extra work |
| HashMap | O(n) | O(n) | Yes |

HashMap wins on time while naturally preserving indices.
