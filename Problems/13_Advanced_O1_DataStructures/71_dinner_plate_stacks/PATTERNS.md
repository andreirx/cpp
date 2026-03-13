# Dinner Plate Stacks - Patterns

## Pattern Category
**Heap-Assisted Index Management**

## Core Pattern: Min-Heap for Leftmost Available

The key insight: use a min-heap to track which stack indices have space.

```cpp
class DinnerPlates {
    int capacity;
    std::vector<std::stack<int>> stacks;
    std::priority_queue<int, std::vector<int>, std::greater<int>> available;
};
```

## Pattern: Lazy Validation

Don't trust heap entries blindly - validate before use:

```cpp
void push(int val) {
    // Clean invalid entries from heap
    while (!available.empty() && available.top() < stacks.size() &&
           stacks[available.top()].size() == capacity) {
        available.pop();
    }

    // Also clean indices beyond current stacks that are now invalid
    while (!available.empty() && available.top() > stacks.size()) {
        available.pop();
    }

    // ... proceed with push
}
```

## Pattern: Rightmost Tracking with Cleanup

For `pop()`, maintain invariant that trailing empty stacks are removed:

```cpp
int pop() {
    // Remove trailing empty stacks
    while (!stacks.empty() && stacks.back().empty()) {
        stacks.pop_back();
    }

    if (stacks.empty()) return -1;

    int val = stacks.back().top();
    stacks.back().pop();
    return val;
}
```

## Detection Signals

1. **Multiple containers with ordering**: "leftmost", "rightmost"
2. **Dynamic availability**: Slots become available/unavailable
3. **Index-based access**: Random access to specific containers
4. **Capacity constraints**: Limited size per container

## Data Structure Composition

```
DinnerPlates
├── vector<stack<int>> stacks    // The actual data
├── priority_queue<int> available // Min-heap of non-full indices
└── int capacity                  // Per-stack limit
```

## Interview Variations

### Variation 1: Add "peekAt" operation
```cpp
int peekAtStack(int index) {
    if (index >= stacks.size() || stacks[index].empty()) return -1;
    return stacks[index].top();
}
```

### Variation 2: Track total element count
```cpp
int totalElements;  // Increment on push, decrement on pop
```

### Variation 3: Different capacity per stack
```cpp
std::vector<int> capacities;  // Per-stack capacity
```

## Common Mistakes

1. **Stale heap entries**: Index in heap but stack is now full
2. **Index out of bounds**: `available.top()` may exceed `stacks.size()`
3. **Empty stack cleanup**: Forgetting to remove trailing empties before pop
4. **Heap corruption**: Pushing same index multiple times

## Mental Model

Think of a **restaurant dishwasher station**:
- Multiple stack positions for plates
- Staff takes from rightmost (freshest wash)
- Machine places at leftmost available spot
- Some positions temporarily blocked (dirty)
- Need to track both ends efficiently

## State Invariants

1. `available` contains only indices with `stacks[i].size() < capacity`
2. After `pop()`, no trailing empty stacks exist
3. Indices in `available` are <= `stacks.size()` (equal means "will create new stack")

## Edge Cases

```cpp
// Single capacity
DinnerPlates(1)
push(1)   // [[1]]
push(2)   // [[1],[2]]
popAtStack(0)  // 1, [[],[2]]
push(3)   // [[3],[2]] - fills the hole
```
