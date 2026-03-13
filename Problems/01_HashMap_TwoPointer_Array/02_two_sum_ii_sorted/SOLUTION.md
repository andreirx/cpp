# Two Sum II (Sorted Array) - Solution

## The Core Insight

Sorted order gives us **directional information**. If current sum is too small, we need a larger number (move left pointer right). If too large, we need a smaller number (move right pointer left).

## Approach: Two Pointers

### Why It Works

Consider pointers at positions `left` and `right`:
- `sum < target`: Every pair involving `nums[left]` with elements `< nums[right]` will also be too small. Discard `nums[left]`.
- `sum > target`: Every pair involving `nums[right]` with elements `> nums[left]` will also be too large. Discard `nums[right]`.

Each move eliminates an entire row or column of the search space matrix.

### Algorithm Steps

```
1. left = 0, right = n-1
2. While left < right:
   a. sum = nums[left] + nums[right]
   b. If sum == target: return [left+1, right+1]  // 1-indexed
   c. If sum < target: left++
   d. If sum > target: right--
3. No solution (guaranteed to exist)
```

### Walkthrough Example

```
nums = [2, 7, 11, 15], target = 9

left=0, right=3: 2+15=17 > 9 → right--
left=0, right=2: 2+11=13 > 9 → right--
left=0, right=1: 2+7=9 == 9 → Return [1, 2]
```

### Visual: Search Space Elimination

```
Target = 9, nums = [2, 7, 11, 15]

     2   7   11  15
2    4   9✓  13  17  ← right-- (17>9)
7        14  18  22  ← right-- (13>9)
11           22  26
15               30

Found at (2,7)
```

## Complexity Analysis

**Time: O(n)**
- Each pointer moves at most n times
- Total operations ≤ 2n

**Space: O(1)**
- Only two pointer variables

## Why Not HashMap Here?

HashMap also works (O(n) time), but:
1. Uses O(n) extra space
2. The sorted property is **given information** - not using it feels wasteful
3. Two pointers is more elegant and cache-friendly

In interviews, choosing the right tool for the constraint shows understanding.

## Edge Cases

1. **Two elements**: `[1, 2]` target=3 → Immediate match
2. **Duplicates**: `[1, 1, 3, 4]` target=2 → Works, both pointers can land on 1s
3. **Negative numbers**: `[-3, -1, 0, 2]` target=-1 → Works, pointer logic unchanged

## Key Difference from Two Sum I

| Aspect | Two Sum I | Two Sum II |
|--------|-----------|------------|
| Input | Unsorted | Sorted |
| Best approach | HashMap | Two Pointers |
| Time | O(n) | O(n) |
| Space | O(n) | O(1) |
| Returns | 0-indexed | 1-indexed |

The sorted constraint enables the O(1) space solution.
