# Patterns to Recognize - Contains Duplicate

## Pattern Category
**Existence Check with Set**

## Recognition Triggers

1. **"Contains duplicate"** - Set membership check
2. **"Appears twice"** - Track what we've seen
3. **"All distinct"** - Set size == array size

## Approaches

| Method | Time | Space |
|--------|------|-------|
| Brute Force | O(n²) | O(1) |
| Sort | O(n log n) | O(1) |
| Hash Set | O(n) | O(n) |

## Mental Model

```cpp
unordered_set<int> seen;
for (int num : nums) {
    if (seen.count(num)) return true;  // Already saw this
    seen.insert(num);
}
return false;
```

## Alternative: Size Check

```cpp
return unordered_set<int>(nums.begin(), nums.end()).size() != nums.size();
```

One-liner, but always processes all elements (no early exit).

## Common Variations

### Contains Duplicate II (distance k)
```cpp
// Use sliding window hash set of size k
unordered_set<int> window;
for (int i = 0; i < n; i++) {
    if (window.count(nums[i])) return true;
    window.insert(nums[i]);
    if (i >= k) window.erase(nums[i - k]);
}
```

### Contains Duplicate III (diff t, distance k)
```cpp
// Use ordered set (multiset) with lower_bound
// Check if any element in [num-t, num+t] exists within window
```

## C++11 Notes

```cpp
// unordered_set for O(1) average operations
#include <unordered_set>

std::unordered_set<int> seen;
seen.insert(num);         // O(1) average
seen.count(num);          // O(1) average, returns 0 or 1
seen.find(num) != seen.end();  // Alternative check

// For sorted approach
std::sort(nums.begin(), nums.end());
std::adjacent_find(nums.begin(), nums.end());  // Find adjacent equal
```
