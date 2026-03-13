# Dinner Plate Stacks

## Problem Statement
Design a data structure that manages an infinite number of stacks with limited capacity:

- **DinnerPlates(int capacity)**: Initialize with given stack capacity
- **push(int val)**: Push to the leftmost stack that isn't full
- **pop()**: Pop from the rightmost non-empty stack
- **popAtStack(int index)**: Pop from specific stack index

## Constraints
- 1 <= capacity <= 2 * 10^4
- 1 <= val <= 2 * 10^4
- 0 <= index <= 10^5
- Up to 2 * 10^5 operations
- pop and popAtStack return -1 if no element available

## Examples

### Example 1
```
DinnerPlates(2)     // capacity = 2
push(1)             // [[1]]
push(2)             // [[1,2]]
push(3)             // [[1,2],[3]]
push(4)             // [[1,2],[3,4]]
push(5)             // [[1,2],[3,4],[5]]
popAtStack(0)       // Returns 2, [[1],[3,4],[5]]
push(20)            // [[1,20],[3,4],[5]]
push(21)            // [[1,20],[3,4],[5,21]]
popAtStack(0)       // Returns 20, [[1],[3,4],[5,21]]
popAtStack(2)       // Returns 21, [[1],[3,4],[5]]
pop()               // Returns 5, [[1],[3,4]]
pop()               // Returns 4, [[1],[3]]
pop()               // Returns 3, [[1]]
pop()               // Returns 1, [[]]
pop()               // Returns -1
```

## Key Insights

1. **Two Tracking Problems**:
   - Leftmost non-full stack for push
   - Rightmost non-empty stack for pop

2. **Heap for Non-Full Tracking**: Use min-heap to find leftmost available slot

3. **Lazy Cleanup**: Don't remove empty stacks immediately; track rightmost valid

4. **Sparse vs Dense**: Many stacks may become empty in middle; need efficient skip

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| push | O(log N) | O(1) amortized |
| pop | O(1) amortized | O(1) |
| popAtStack | O(log N) | O(1) |

Where N = number of stacks

## Why This Is Tricky

- `popAtStack` creates holes that must be filled by future pushes
- `pop` must skip trailing empty stacks efficiently
- Stack indices are not necessarily contiguous

## Related Problems
- Min Stack - Stack with O(1) operations
- Design Browser History - Index-based access
- LRU Cache - Tracking order with efficient updates
