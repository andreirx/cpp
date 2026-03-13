# Patterns to Recognize - 3Sum

## Pattern Category
**Reduction + Two Pointers**: Reduce n-sum to (n-1)-sum problem

## Recognition Triggers

1. **"Find triplets/tuples that sum to X"** - n-Sum pattern
2. **"No duplicate results"** - Need skip logic after sorting
3. **"All combinations"** - Systematic enumeration needed

## Mental Model

```
Sort the array
For each i from 0 to n-3:
    Skip duplicates for i
    Use Two Sum II on [i+1, n-1] with target = -nums[i]
```

## The Two Pointer Approach

After sorting and fixing `nums[i]`:
```
left = i + 1, right = n - 1
target = -nums[i]

while left < right:
    sum = nums[left] + nums[right]
    if sum == target:
        record triplet
        skip duplicate lefts
        skip duplicate rights
    elif sum < target: left++
    else: right--
```

## Why Sort First?

1. Enables two-pointer technique (O(n) inner loop)
2. Enables easy duplicate skipping (adjacent duplicates)
3. Results are naturally ordered

## Time & Space

| Approach | Time | Space |
|----------|------|-------|
| Brute Force | O(n³) | O(1) + output |
| Sort + Two Pointers | O(n²) | O(1) + output |
| Hash Set | O(n²) | O(n) |

## Duplicate Handling - Critical!

```cpp
// Skip duplicate i values
if (i > 0 && nums[i] == nums[i-1]) continue;

// After finding triplet, skip duplicate left/right
while (left < right && nums[left] == nums[left+1]) left++;
while (left < right && nums[right] == nums[right-1]) right--;
left++;
right--;
```

## Common Mistakes

1. **Not sorting first**: Can't use two pointers on unsorted array
2. **Wrong duplicate skip**: Skip AFTER checking, not before
3. **Off-by-one in skip**: Check `nums[i] == nums[i-1]`, not `nums[i] == nums[i+1]`
4. **Forgetting to move pointers after match**: Must increment left AND decrement right

## Related Problems

- Two Sum / Two Sum II
- 4Sum → generalize to k-Sum
- 3Sum Closest
- 3Sum Smaller

## Extension: k-Sum

```cpp
// Generalized k-Sum: recursively reduce to 2-Sum
vector<vector<int>> kSum(vector<int>& nums, int target, int k, int start) {
    if (k == 2) return twoSum(nums, target, start);
    vector<vector<int>> result;
    for (int i = start; i < nums.size() - k + 1; i++) {
        if (i > start && nums[i] == nums[i-1]) continue;
        for (auto& subset : kSum(nums, target - nums[i], k - 1, i + 1)) {
            subset.insert(subset.begin(), nums[i]);
            result.push_back(subset);
        }
    }
    return result;
}
```
