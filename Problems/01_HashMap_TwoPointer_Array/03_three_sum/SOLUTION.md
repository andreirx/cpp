# Three Sum - Solution

## The Core Insight

Reduce 3Sum to 2Sum. Fix one element, then find two others that sum to its negation. Sorting enables both efficient search AND duplicate skipping.

## Approach: Sort + Two Pointers

### Why It Works

After sorting:
1. Fix `nums[i]` as the first element
2. Find `nums[j] + nums[k] = -nums[i]` using two pointers on the remaining subarray
3. Skip duplicates at all three positions to avoid duplicate triplets

### Algorithm Steps

```
1. Sort the array
2. For each i from 0 to n-3:
   a. Skip if nums[i] == nums[i-1] (avoid duplicate first element)
   b. If nums[i] > 0: break (sorted, can't sum to 0 with positive numbers)
   c. left = i+1, right = n-1
   d. While left < right:
      - sum = nums[i] + nums[left] + nums[right]
      - If sum == 0:
        * Add triplet to result
        * Skip duplicate nums[left] and nums[right]
        * left++, right--
      - If sum < 0: left++
      - If sum > 0: right--
3. Return result
```

### Walkthrough Example

```
nums = [-1, 0, 1, 2, -1, -4]
After sort: [-4, -1, -1, 0, 1, 2]

i=0, nums[i]=-4: Need two numbers summing to 4
  left=1, right=5: -1+2=1 < 4 → left++
  left=2, right=5: -1+2=1 < 4 → left++
  left=3, right=5: 0+2=2 < 4 → left++
  left=4, right=5: 1+2=3 < 4 → left++
  left=5: left >= right, done

i=1, nums[i]=-1: Need two numbers summing to 1
  left=2, right=5: -1+2=1 == 1 → Found [-1,-1,2]!
  Skip duplicates, left=3, right=4
  left=3, right=4: 0+1=1 == 1 → Found [-1,0,1]!
  left=4, right=3: done

i=2, nums[i]=-1: Skip (duplicate of i=1)

i=3, nums[i]=0: Need two numbers summing to 0
  left=4, right=5: 1+2=3 > 0 → right--
  left=4, right=4: done

Result: [[-1,-1,2], [-1,0,1]]
```

## Complexity Analysis

**Time: O(n²)**
- Sorting: O(n log n)
- Outer loop: O(n)
- Inner two-pointer: O(n) per iteration
- Total: O(n log n) + O(n²) = O(n²)

**Space: O(1)** (excluding output)
- Sorting in-place, only pointer variables

## Duplicate Handling - Critical

Three places to skip duplicates:

```cpp
// 1. Skip duplicate first element
if (i > 0 && nums[i] == nums[i-1]) continue;

// 2. Skip duplicate second element (after finding triplet)
while (left < right && nums[left] == nums[left+1]) left++;

// 3. Skip duplicate third element (after finding triplet)
while (left < right && nums[right] == nums[right-1]) right--;
```

## Early Termination Optimization

```cpp
// All remaining elements positive - can't sum to 0
if (nums[i] > 0) break;

// Smallest possible sum > 0 - no valid triplets
if (nums[i] + nums[i+1] + nums[i+2] > 0) break;

// Largest possible sum < 0 - skip this i
if (nums[i] + nums[n-2] + nums[n-1] < 0) continue;
```

## Edge Cases

1. **Array too small**: n < 3 → return empty
2. **All zeros**: [0,0,0,0] → [[0,0,0]] (single triplet)
3. **No solution**: [1,2,3] → [] (all positive)
4. **Many duplicates**: Need proper skip logic

## Why Not HashMap for Inner Loop?

Could use HashMap like Two Sum I, but:
1. Need extra logic for duplicate handling
2. Two pointers naturally skip duplicates by moving
3. O(1) space vs O(n) space
4. Cache-friendly sequential access
