# Patterns to Recognize - Daily Temperatures

## Pattern Category
**Monotonic Stack (Decreasing)**

## Recognition Triggers

1. **"Next greater/warmer"** - Looking for next larger element
2. **"Days to wait"** - Distance to next occurrence
3. **"For each element"** - Stack to avoid O(n²)

## Key Insight

Maintain stack of indices with decreasing temperatures.
When we see a warmer day, pop and calculate distances.

## The Template

```cpp
vector<int> dailyTemperatures(vector<int>& temps) {
    int n = temps.size();
    vector<int> result(n, 0);
    stack<int> stk;  // Indices

    for (int i = 0; i < n; i++) {
        while (!stk.empty() && temps[i] > temps[stk.top()]) {
            int prevIdx = stk.top();
            stk.pop();
            result[prevIdx] = i - prevIdx;
        }
        stk.push(i);
    }

    return result;
}
```

## Visual Example

```
temps = [73, 74, 75, 71, 69, 72, 76, 73]

i=0: push 0. Stack: [0]
i=1: 74>73, pop 0, result[0]=1. push 1. Stack: [1]
i=2: 75>74, pop 1, result[1]=1. push 2. Stack: [2]
i=3: 71<75, push 3. Stack: [2,3]
i=4: 69<71, push 4. Stack: [2,3,4]
i=5: 72>69, pop 4, result[4]=1.
     72>71, pop 3, result[3]=2. push 5. Stack: [2,5]
i=6: 76>72, pop 5, result[5]=1.
     76>75, pop 2, result[2]=4. push 6. Stack: [6]
i=7: 73<76, push 7. Stack: [6,7]

Result: [1,1,4,2,1,1,0,0]
```

## Time & Space Complexity

- Time: O(n) - each element pushed/popped once
- Space: O(n) for stack

## Why Monotonic Stack?

Without stack: For each element, scan right = O(n²)
With stack: Each element enters and leaves once = O(n)

## Common Mistakes

1. **Storing values instead of indices**: Need indices for distance
2. **Wrong comparison direction**: `>` for next warmer
3. **Forgetting remaining elements**: They stay 0 (no warmer day)

## Interview Discussion Points

1. **Why store indices, not values?**
   - Need to calculate distance `i - prevIdx`
   - Can always get value via `temps[stk.top()]`

2. **Why is it O(n) despite nested loops?**
   - Each element is pushed exactly once
   - Each element is popped at most once
   - Total operations: 2n = O(n)

3. **Decreasing vs increasing stack?**
   - Decreasing: "next greater" problems
   - Increasing: "next smaller" problems
   - This problem needs next greater (warmer)

4. **What about remaining elements in stack?**
   - They have no warmer day ahead
   - Default value 0 (from vector initialization) is correct

## C++11 Specific Notes

```cpp
// STL Tools for Monotonic Stack
#include <stack>    // LIFO structure
#include <vector>   // Result array

// Stack of indices (not values!)
std::stack<int> stk;

// Initialize result with default 0
std::vector<int> result(n, 0);

// Stack operations
stk.push(i);
stk.top();    // Peek
stk.pop();    // Remove (no return value in C++)
stk.empty();  // Check empty
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<int>` | LIFO for monotonic order |
| **Result** | `std::vector<int>` | O(1) random access |
| **Default Init** | `vector<int>(n, 0)` | Elements with no warmer day |

## Related Problems

- Next Greater Element I, II
- Largest Rectangle in Histogram
- Trapping Rain Water
- Stock Span Problem
