# Patterns to Recognize - Koko Eating Bananas

## Pattern Category
**Binary Search on Answer Space**

## Recognition Triggers

1. **"Minimum speed"** - Optimization problem
2. **"Within H hours"** - Constraint satisfaction
3. **"Monotonic property"** - If speed K works, K+1 also works

## Key Insight

Binary search on possible speeds, not on array.
Check: "Can Koko finish at speed K within H hours?"

## The Template

```cpp
int minEatingSpeed(vector<int>& piles, int h) {
    int left = 1;
    int right = *max_element(piles.begin(), piles.end());

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (canFinish(piles, mid, h)) {
            right = mid;  // Try slower
        } else {
            left = mid + 1;  // Need faster
        }
    }

    return left;
}

bool canFinish(vector<int>& piles, int speed, int h) {
    long hours = 0;
    for (int pile : piles) {
        hours += (pile + speed - 1) / speed;  // Ceiling division
    }
    return hours <= h;
}
```

## Binary Search on Answer Pattern

```
1. Identify search space (min to max possible answer)
2. Define feasibility check function
3. Binary search: if feasible, try smaller; else try larger
4. Return first feasible answer
```

## Visual Example

```
piles = [3, 6, 7, 11], h = 8

Speed 1: hours = 3+6+7+11 = 27 > 8, too slow
Speed 11: hours = 1+1+1+1 = 4 < 8, can try slower
Speed 6: hours = 1+1+2+2 = 6 < 8, can try slower
Speed 4: hours = 1+2+2+3 = 8 ≤ 8, exactly!

Answer: 4
```

## Time & Space Complexity

- Time: O(n log M) where M = max pile size
- Space: O(1)

## Ceiling Division Trick

```cpp
(pile + speed - 1) / speed  // Equivalent to ceil(pile / speed)
```

Avoids floating point.

## Common Mistakes

1. **Search range**: Left starts at 1 (not 0)
2. **Integer overflow**: Use `long` for hours sum
3. **Ceiling division**: Must round up, not down

## Interview Discussion Points

1. **What makes this "binary search on answer"?**
   - Not searching in array, searching possible speeds
   - Monotonic: if speed K works, K+1 works too
   - Find minimum K that satisfies constraint

2. **Why is ceiling division important?**
   - Koko eats ceil(pile/speed) hours per pile
   - Can't eat fraction of an hour
   - Use `(pile + speed - 1) / speed` to avoid float

3. **What's the search space?**
   - Minimum: 1 (slowest possible)
   - Maximum: max pile size (eat any pile in 1 hour)
   - Never need faster than max pile

4. **Why use `left < right` vs `left <= right`?**
   - Finding first valid answer
   - Converges to answer when left == right
   - Alternative formulations work too

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::max_element

// Find max element for upper bound
int right = *std::max_element(piles.begin(), piles.end());

// Binary search template
while (left < right) {
    int mid = left + (right - left) / 2;  // Overflow-safe
    if (canFinish(piles, mid, h)) {
        right = mid;      // Try smaller
    } else {
        left = mid + 1;   // Need larger
    }
}

// Feasibility check - use long for sum
long hours = 0;
for (int pile : piles) {
    hours += (pile + speed - 1) / speed;  // Ceiling division
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Max Element** | `std::max_element` | Upper bound of search |
| **Large Sum** | `long` type | Prevent overflow |
| **Ceiling Div** | `(a + b - 1) / b` | Integer ceiling |
| **Iteration** | Range-based for | Sum hours |

**Pattern:** Binary search on answer is a powerful technique. Recognize the monotonic property: "if X works, X+1 works."

## Similar Problems

- Capacity to Ship Packages
- Split Array Largest Sum
- Magnetic Force Between Balls
