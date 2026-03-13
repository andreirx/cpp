# Patterns to Recognize - Min Stack

## Pattern Category
**Augmented Data Structure**

## Recognition Triggers

1. **"O(1) getMin"** - Need constant time access
2. **"Stack operations"** - LIFO behavior
3. **"Design"** - Custom data structure

## Key Insight

Track minimum at each stack level. When we pop, we know the minimum of remaining elements.

## Two Approaches

### 1. Two Stacks

```cpp
class MinStack {
    stack<int> dataStack;
    stack<int> minStack;

public:
    void push(int val) {
        dataStack.push(val);
        if (minStack.empty() || val <= minStack.top()) {
            minStack.push(val);
        }
    }

    void pop() {
        if (dataStack.top() == minStack.top()) {
            minStack.pop();
        }
        dataStack.pop();
    }

    int top() { return dataStack.top(); }
    int getMin() { return minStack.top(); }
};
```

### 2. Store Pairs

```cpp
class MinStack {
    stack<pair<int, int>> stk;  // (value, currentMin)

public:
    void push(int val) {
        int newMin = stk.empty() ? val : min(val, stk.top().second);
        stk.push({val, newMin});
    }

    void pop() { stk.pop(); }
    int top() { return stk.top().first; }
    int getMin() { return stk.top().second; }
};
```

## Time & Space Complexity

All operations: O(1) time
Space: O(n) for both stacks/pairs

## Why `<=` in MinStack Push?

```cpp
if (val <= minStack.top())  // Not just <
```

Handle duplicates: if min is 5, push another 5.
When we pop one 5, min should still be 5.

## Common Mistakes

1. **Using `<` instead of `<=`**: Breaks duplicate handling
2. **Forgetting empty check**: `minStack.empty()` before comparing
3. **Not syncing pops**: If data equals min, pop from both

## Interview Discussion Points

1. **Two stacks vs pairs approach?**
   - Two stacks: Space efficient when many non-min elements
   - Pairs: Simpler code, consistent space
   - Both valid for interview

2. **Why `<=` for min push?**
   - Duplicates: push(5), push(5), pop()
   - Min should still be 5
   - Must track duplicate minimums

3. **Can we do better than O(n) space?**
   - Not for general case
   - If values bounded, can use bit manipulation tricks
   - But O(n) is expected

4. **Thread-safe version?**
   - Add mutex for all operations
   - Or lock-free with atomic compare-and-swap
   - Advanced follow-up

## C++11 Specific Notes

```cpp
#include <stack>
#include <utility>  // std::pair
#include <algorithm>  // std::min

// Option 1: Two stacks
std::stack<int> dataStack;
std::stack<int> minStack;

// Option 2: Stack of pairs (C++11 brace init)
std::stack<std::pair<int, int>> stk;  // {value, currentMin}
stk.push({val, newMin});

// Access pair elements
stk.top().first;   // value
stk.top().second;  // min

// C++11 min with initializer
int newMin = stk.empty() ? val : std::min(val, stk.top().second);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<int>` or `std::stack<pair<int,int>>` | LIFO structure |
| **Pair** | `std::pair<int, int>` | Store (value, min) together |
| **Min** | `std::min` | Compare current with stack min |

**Design pattern:** This is an augmented data structure - tracking extra info (min) alongside primary data.

## Related Problems

- Max Stack
- Implement Queue using Stacks
- Design Circular Queue
- Stock Span Problem
