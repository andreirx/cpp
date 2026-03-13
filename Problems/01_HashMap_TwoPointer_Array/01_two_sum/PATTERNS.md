# Patterns to Recognize - Two Sum

## Pattern Category
**Complement Search** - For each element, we need to find if its complement exists.

## Recognition Triggers

1. **"Find two elements that sum to X"** - Classic complement problem
2. **"Return indices"** - Need to track positions, not just values
3. **"Exactly one solution"** - No edge cases for multiple solutions

## Mental Model

```
For each num:
    complement = target - num
    If complement exists in seen elements → found!
    Otherwise → remember this num
```

## Key Data Structures

| Approach | Data Structure | Time | Space |
|----------|---------------|------|-------|
| Brute Force | Nested loops | O(n²) | O(1) |
| Optimized | HashMap (unordered_map) | O(n) | O(n) |
| If Sorted | Two Pointers | O(n) | O(1) |

## Common Mistakes

1. **Using same element twice**: Check `seen[complement] != i`
2. **Order of check vs insert**: Check FIRST, then insert (or you might find the element itself)
3. **Returning indices vs values**: Problem asks for indices

## Related Problems

- Two Sum II (sorted input) → Two Pointers
- 3Sum → Sort + Two Pointers
- 4Sum → Generalize
- Two Sum III (data structure design)

## Interview Discussion Points

1. **Why HashMap over sorting?**
   - Sorting destroys original indices
   - HashMap is O(n), sorting is O(n log n)

2. **What if duplicates exist?**
   - Problem guarantees exactly one solution
   - In HashMap approach, we find match before overwriting

3. **Hash collision handling:**
   - Chaining: linked list at each bucket
   - Open addressing: probe next slots
   - C++ `unordered_map` uses chaining

## C++11 Specific Notes

```cpp
// Use unordered_map for O(1) average lookup
#include <unordered_map>

// Initialization with brace syntax
std::unordered_map<int, int> seen;

// Using auto and range-based for (if needed)
for (const auto& [key, value] : seen) { }

// emplace vs insert (C++11)
seen.emplace(num, index);  // constructs in-place
```
