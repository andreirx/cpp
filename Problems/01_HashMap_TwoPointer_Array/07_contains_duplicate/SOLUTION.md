# Contains Duplicate - Solution

## The Core Insight

We need to detect if any value appears more than once. A set tracks seen values with O(1) lookup.

## Approach 1: HashSet

### Why It Works

As we iterate, check if current element was already seen. If yes → duplicate. If no → add to seen set.

### Algorithm Steps

```
1. Create empty HashSet
2. For each element in array:
   a. If element in set: return true (duplicate found)
   b. Add element to set
3. Return false (no duplicates)
```

### Walkthrough Example

```
nums = [1, 2, 3, 1]

i=0: 1 not in {} → add, set = {1}
i=1: 2 not in {1} → add, set = {1, 2}
i=2: 3 not in {1, 2} → add, set = {1, 2, 3}
i=3: 1 in {1, 2, 3} → return true!
```

### Complexity
- Time: O(n)
- Space: O(n)

## Approach 2: Sorting

### Why It Works

After sorting, duplicates are adjacent. One pass to check neighbors.

### Algorithm Steps

```
1. Sort array
2. For i from 1 to n-1:
   a. If nums[i] == nums[i-1]: return true
3. Return false
```

### Complexity
- Time: O(n log n)
- Space: O(1) if in-place sort, O(n) otherwise

## Approach 3: Compare Set Size

### Why It Works

If all elements are unique, set size equals array size.

```cpp
return std::set<int>(nums.begin(), nums.end()).size() != nums.size();
```

One-liner but same complexity as Approach 1.

## Comparison

| Approach | Time | Space | Modifies Input |
|----------|------|-------|----------------|
| HashSet | O(n) | O(n) | No |
| Sorting | O(n log n) | O(1)* | Yes |
| Set Size | O(n) | O(n) | No |

*O(1) only with in-place sort

## Which to Choose?

- **Default**: HashSet - optimal time, simple code
- **Memory constrained**: Sort in-place (if allowed to modify)
- **One-liner needed**: Set size comparison

## Early Exit Optimization

HashSet approach naturally exits early on first duplicate. Sorting must complete before checking, but can still exit early during the neighbor check.

```cpp
// HashSet: exits at first duplicate
for (int n : nums) {
    if (seen.count(n)) return true;  // Early exit
    seen.insert(n);
}

// Sorting: must sort all, then can exit early
std::sort(nums.begin(), nums.end());
for (int i = 1; i < nums.size(); i++) {
    if (nums[i] == nums[i-1]) return true;  // Early exit
}
```

## Edge Cases

1. **Empty array**: [] → false (no elements, no duplicates)
2. **Single element**: [1] → false (can't duplicate with one element)
3. **All same**: [1,1,1] → true
4. **All different**: [1,2,3] → false

## C++ Implementation Notes

```cpp
// HashSet approach
std::unordered_set<int> seen;
for (int n : nums) {
    if (!seen.insert(n).second) return true;  // insert returns pair<iter, bool>
}
return false;
```

The `insert` return value (`pair.second`) indicates if insertion happened. If false, element already existed → duplicate.

## Relation to Other Problems

This is the simplest "find duplicate" problem. Variations include:
- Find THE duplicate (when exactly one duplicate exists)
- Find ALL duplicates
- Contains duplicate within K distance
- Contains duplicate within K value range
