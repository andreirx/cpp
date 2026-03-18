# Implement Queue using Stacks - Solution

## The Core Insight

Stacks reverse order. Two reversals = original order.

```
Input:  1, 2, 3 (push order)
Stack1: [1, 2, 3] (3 on top)
Transfer to Stack2: [3, 2, 1] (1 on top)
Pop order: 1, 2, 3 (FIFO achieved!)
```

## Approach: Two Stacks with Lazy Transfer

### Data Structures

```cpp
stack<int> input;   // Receives all pushes
stack<int> output;  // Serves all pops/peeks
```

### Operations

**push(x):** Always push to input stack. O(1).

**pop():**
1. If output is empty, transfer all from input to output
2. Pop from output

**peek():**
1. If output is empty, transfer all from input to output
2. Return top of output

**empty():** Both stacks must be empty.

### Why Lazy?

Eager approach transfers on every push or every pop = O(n) per operation.

Lazy approach only transfers when output is empty:
- Each element is pushed once, transferred once, popped once
- Total cost per element = O(3) = O(1) amortized

## Walkthrough

```
push(1): input=[1], output=[]
push(2): input=[1,2], output=[]
push(3): input=[1,2,3], output=[]

pop():
  output empty → transfer
  input=[1,2,3] → output=[3,2,1], input=[]
  pop output → return 1
  output=[3,2]

peek():
  output not empty
  return 2

pop():
  output not empty
  pop output → return 2
  output=[3]

push(4): input=[4], output=[3]

pop():
  output not empty
  pop output → return 3
  output=[]

pop():
  output empty → transfer
  input=[4] → output=[4], input=[]
  pop output → return 4
```

## Complexity Analysis

| Operation | Time (Amortized) | Space |
|-----------|------------------|-------|
| push | O(1) | O(1) |
| pop | O(1) | O(1) |
| peek | O(1) | O(1) |
| empty | O(1) | O(1) |

**Total Space:** O(n) where n = number of elements

## What is Amortized Analysis?

Amortized analysis determines the **average cost per operation** over a worst-case sequence
of operations. It is NOT average-case analysis (which assumes a probability distribution
over inputs). Amortized analysis is a worst-case guarantee: for ANY sequence of n
operations, the total cost is at most T(n), so the amortized cost per operation is T(n)/n.

**Three standard methods:**

1. **Aggregate analysis** (used here): Count total work across all operations, divide by n.
2. **Accounting method**: Assign each operation a "charge." Cheap operations are overcharged
   (credit saved). Expensive operations use saved credits. If credits never go negative,
   the charge is a valid amortized bound.
3. **Potential method**: Define a potential function on the data structure's state. Amortized
   cost = actual cost + change in potential. If potential never drops below initial, the
   amortized bound holds.

**Why "amortized O(1)" is stronger than "O(1) on average":**

"O(1) on average" means: if you pick a random operation, it's probably O(1), but some
unlucky sequences might have O(n) per operation. "Amortized O(1)" means: even the WORST
sequence of n operations costs O(n) total. No sequence can break the bound. This is a
deterministic guarantee, not a probabilistic one.

## Amortized Analysis Proof

Using aggregate analysis:
- n pushes: O(n) total
- Each element transferred at most once: O(n) total
- n pops: O(n) total

Total for n operations: O(3n) = O(n)
Per operation: O(1) amortized

## Alternative: Eager Transfer

Transfer on every push (not recommended):
```cpp
void push(int x) {
    // Move all from output to input
    while (!output.empty()) {
        input.push(output.top());
        output.pop();
    }
    // Push new element
    input.push(x);
    // Move all back
    while (!input.empty()) {
        output.push(input.top());
        input.pop();
    }
}

int pop() {
    return output.pop();  // O(1)
}
```

Push is O(n), but pop is O(1). Less efficient overall.
