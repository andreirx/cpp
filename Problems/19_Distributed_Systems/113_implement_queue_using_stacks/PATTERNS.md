# Patterns to Recognize - Queue using Stacks

## Pattern Category
**Data Structure Simulation** - Implement one ADT using another.

## Recognition Triggers

1. **"Implement X using Y"** - ADT simulation
2. **"Only using two stacks"** - Constraint-based design
3. **FIFO vs LIFO conversion** - Stack reverses order

## Mental Model

```
Stack: LIFO (Last-In-First-Out)
  push(1), push(2), push(3)
  pop() → 3, pop() → 2, pop() → 1

Queue: FIFO (First-In-First-Out)
  push(1), push(2), push(3)
  pop() → 1, pop() → 2, pop() → 3

Key Insight: Two stacks can reverse order twice = original order
  Stack1: [1, 2, 3] (3 on top)
  Transfer to Stack2: [3, 2, 1] (1 on top)
  Pop from Stack2: 1, 2, 3 (FIFO!)
```

## Approaches

| Approach | push | pop | peek |
|----------|------|-----|------|
| Eager Transfer | O(n) | O(1) | O(1) |
| Lazy Transfer | O(1) | O(1)* | O(1)* |

*Amortized

## Lazy Transfer (Optimal)

```cpp
stack<int> input;   // For push
stack<int> output;  // For pop/peek

void push(int x) {
    input.push(x);  // O(1)
}

int pop() {
    if (output.empty()) {
        // Transfer all from input to output
        while (!input.empty()) {
            output.push(input.top());
            input.pop();
        }
    }
    int result = output.top();
    output.pop();
    return result;
}
```

## Why Amortized O(1)?

Each element:
1. Pushed to input once: O(1)
2. Transferred to output once: O(1)
3. Popped from output once: O(1)

Total: O(3) per element = O(1) amortized.

## Common Mistakes

1. **Transferring on every pop**: O(n) instead of amortized O(1)
2. **Forgetting to check output first**: Only transfer when output empty
3. **Empty check**: Must check both stacks

## C++11 Specific Notes

```cpp
#include <stack>

class MyQueue {
    std::stack<int> input, output;

    void transfer() {
        while (!input.empty()) {
            output.push(input.top());
            input.pop();
        }
    }

public:
    void push(int x) { input.push(x); }

    int pop() {
        if (output.empty()) transfer();
        int val = output.top();
        output.pop();
        return val;
    }

    int peek() {
        if (output.empty()) transfer();
        return output.top();
    }

    bool empty() {
        return input.empty() && output.empty();
    }
};
```

## Related Problems

- Implement Stack using Queues (LC 225)
- Min Stack (LC 155)
- Design Circular Queue (LC 622)
