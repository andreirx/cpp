# Patterns to Recognize - Two Sum II (Sorted)

## Pattern Category
**Converging Two Pointers** on sorted array

## Recognition Triggers

1. **"Sorted array"** - Major hint for two pointers or binary search
2. **"Constant space"** - Cannot use hash map
3. **"Find pair with sum"** - Two pointer candidate

## Mental Model

```
left = 0, right = n-1

while left < right:
    sum = nums[left] + nums[right]
    if sum == target: found!
    if sum < target: need larger sum → move left right
    if sum > target: need smaller sum → move right left
```

## The Invariant

- If `sum < target`: Moving `left` right increases the sum (sorted ascending)
- If `sum > target`: Moving `right` left decreases the sum
- We never miss the answer because we only eliminate impossible pairs

## Proof of Correctness

Suppose answer is at indices `(i, j)` where `i < j`.
- We start with `left=0, right=n-1`
- If we ever have `left > i`, we've already "passed" the left answer
- But we only increment `left` when `sum < target`
- If `left=i`, then `sum = nums[i] + nums[right] >= nums[i] + nums[j] = target`
- So we wouldn't increment `left` past `i`

## Time & Space

| Approach | Time | Space |
|----------|------|-------|
| Two Pointers | O(n) | O(1) |
| Binary Search | O(n log n) | O(1) |
| Hash Map | O(n) | O(n) - violates constraint |

## Common Mistakes

1. **1-indexed output**: Problem asks for 1-indexed, add 1 to results
2. **Forgetting sorted property**: Don't use hash map when two pointers work
3. **Moving wrong pointer**: Remember: too small → move left, too large → move right

## Related Problems

- Two Sum I (unsorted) → HashMap
- 3Sum → Sort + Two Pointers
- Container With Most Water → Two Pointers
- Trapping Rain Water → Two Pointers

## C++11 Implementation Notes

```cpp
// Clean two-pointer template
int left = 0, right = static_cast<int>(nums.size()) - 1;

while (left < right) {
    int sum = nums[left] + nums[right];
    if (sum == target) {
        return {left + 1, right + 1};  // 1-indexed
    } else if (sum < target) {
        ++left;
    } else {
        --right;
    }
}
```
