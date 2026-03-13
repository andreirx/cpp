# Dinner Plate Stacks - Solution

## The Core Insight

Track **leftmost non-full stack** with a min-heap. Track **rightmost non-empty stack** by removing trailing empty stacks.

## Data Structure Design

```cpp
vector<stack<int>> stacks;
priority_queue<int, vector<int>, greater<int>> available;  // Min-heap of non-full indices
int capacity;
```

## Operations

### Push(val)

```
1. Clean stale entries from heap (indices now full or out of range)
2. If no available slot, create new stack
3. Push to leftmost available stack
4. If stack is now full, it's no longer available
```

### Pop()

```
1. Remove trailing empty stacks
2. If no stacks, return -1
3. Pop from rightmost stack
4. Mark this index as available (now has space)
```

### PopAtStack(index)

```
1. If index out of range or stack empty, return -1
2. Pop from specified stack
3. Mark this index as available
```

## Complexity Analysis

**Push: O(log n)** for heap operations

**Pop: O(1)** amortized (trailing cleanup)

**PopAtStack: O(log n)** for heap push

## C++ Implementation

```cpp
class DinnerPlates {
    int capacity;
    vector<stack<int>> stacks;
    priority_queue<int, vector<int>, greater<int>> available;

public:
    DinnerPlates(int cap) : capacity(cap) {}

    void push(int val) {
        // Clean stale entries
        while (!available.empty() &&
               (available.top() >= stacks.size() ||
                stacks[available.top()].size() == capacity)) {
            available.pop();
        }

        int idx;
        if (available.empty()) {
            idx = stacks.size();
            stacks.push_back(stack<int>());
        } else {
            idx = available.top();
        }

        stacks[idx].push(val);

        if (stacks[idx].size() == capacity) {
            if (!available.empty() && available.top() == idx) {
                available.pop();
            }
        } else if (available.empty() || available.top() != idx) {
            available.push(idx);
        }
    }

    int pop() {
        while (!stacks.empty() && stacks.back().empty()) {
            stacks.pop_back();
        }
        if (stacks.empty()) return -1;

        int val = stacks.back().top();
        stacks.back().pop();
        available.push(stacks.size() - 1);
        return val;
    }

    int popAtStack(int index) {
        if (index >= stacks.size() || stacks[index].empty()) {
            return -1;
        }

        int val = stacks[index].top();
        stacks[index].pop();
        available.push(index);
        return val;
    }
};
```

## Walkthrough Example

```
DinnerPlates(2)

push(1): stacks=[[1]], available=[]
push(2): stacks=[[1,2]], available=[] (full)
push(3): new stack, stacks=[[1,2],[3]], available=[1]
push(4): stacks=[[1,2],[3,4]], available=[]
push(5): new stack, stacks=[[1,2],[3,4],[5]]

popAtStack(0): returns 2, stacks=[[1],[3,4],[5]], available=[0]

push(20): goes to index 0, stacks=[[1,20],[3,4],[5]]
```

## Key Insight: Lazy Validation

The min-heap may contain stale indices (stacks that are now full or don't exist). Clean them lazily when pushing rather than eagerly on every popAtStack.

## Edge Cases

1. **Pop from empty**: Return -1
2. **PopAtStack invalid index**: Return -1
3. **All stacks become empty**: Clean trailing, eventually return -1
4. **Capacity 1**: Every push fills a stack

---

# TECH LEAD ESCALATION

## The Interview Trap: Stale Heap Entries

**Problem: Heap contains indices that are no longer valid**

```cpp
void push(int val) {
    // Clean stale entries - O(k) where k = stale entries
    while (!available.empty() &&
           (available.top() >= stacks.size() ||
            stacks[available.top()].size() == capacity)) {
        available.pop();
    }
    // ...
}
```

**Why entries become stale:**
1. `popAtStack(5)` adds 5 to heap (stack 5 now has space)
2. `pop()` removes trailing empty stacks including stack 5
3. `stacks.size()` is now < 5, but heap still contains 5

**Alternative: Lazy deletion with validity check**

```cpp
struct HeapEntry {
    int index;
    int generation;  // Incremented when stack changes
};

class DinnerPlates {
    vector<int> stackGeneration;  // Per-stack generation counter

    bool isValid(const HeapEntry& e) {
        return e.index < stacks.size() &&
               e.generation == stackGeneration[e.index] &&
               stacks[e.index].size() < capacity;
    }
};
```

This avoids the cleanup loop but adds memory overhead.

## Memory Layout: Stack of Stacks

**Current structure:**
```cpp
vector<stack<int>> stacks;
// vector: contiguous array of stack objects
// Each stack: separate heap allocation for its elements
```

**Memory fragmentation:**
```
stacks[0] → heap alloc → [1, 2, 3]
stacks[1] → heap alloc → [4, 5, 6]
stacks[2] → heap alloc → [7, 8, 9]
```

**Production optimization: Flat storage**

```cpp
class DinnerPlatesFlat {
    int capacity;
    vector<int> data;  // All elements contiguously
    vector<int> stackTop;  // stackTop[i] = next write position for stack i

    // Stack i uses indices [i * capacity, (i+1) * capacity)

    void push(int val) {
        int idx = findAvailableStack();
        int pos = idx * capacity + stackTop[idx];
        data[pos] = val;
        stackTop[idx]++;
    }
};
```

**Trade-off:** Fixed capacity per stack, but cache-friendly sequential access.

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentDinnerPlates {
    std::mutex mtx;
    DinnerPlates dp;

    void push(int val) {
        std::lock_guard<std::mutex> lock(mtx);
        dp.push(val);
    }
};
```

### Level 2: Sharded Approach

```cpp
class ShardedDinnerPlates {
    static const int NUM_SHARDS = 16;
    array<DinnerPlates, NUM_SHARDS> shards;
    array<std::mutex, NUM_SHARDS> mutexes;
    atomic<int> nextShard{0};

    void push(int val) {
        int shard = nextShard.fetch_add(1) % NUM_SHARDS;
        std::lock_guard<std::mutex> lock(mutexes[shard]);
        shards[shard].push(val);
    }

    int pop() {
        // Must try all shards to find rightmost
        // Complex coordination required
    }
};
```

**Problem:** `pop()` needs global view (rightmost stack). Sharding breaks this.

### Lock-Free: Not Practical

The heap + vector + index tracking is too complex for lock-free implementation. Best approach: single lock with fast operations.

## Interview Discussion Points

**Q: "What if capacity is very large (e.g., 10^9)?"**

Don't pre-allocate:
```cpp
void push(int val) {
    // Don't create stack until needed
    if (available.empty() || available.top() >= stacks.size()) {
        stacks.push_back(stack<int>());
    }
    // ...
}
```

Current impl already does this (lazy stack creation).

**Q: "How to support peekAtStack(index)?"**

```cpp
int peekAtStack(int index) {
    if (index >= stacks.size() || stacks[index].empty()) {
        return -1;
    }
    return stacks[index].top();  // O(1), no modification
}
```

**Q: "How to support pushAtStack(index, val)?"**

```cpp
void pushAtStack(int index, int val) {
    while (stacks.size() <= index) {
        stacks.push_back(stack<int>());
    }

    if (stacks[index].size() < capacity) {
        stacks[index].push(val);
        // Must update available heap if stack was full before
        // But we just pushed, so it might still not be "available"
    }
    // What if stack is full? Reject? Overflow to next?
}
```

Design decision: Reject push to full stack, or auto-expand?

**Q: "Amortized analysis of cleanup loop?"**

Each index is:
- Added to heap once (when stack gets space)
- Removed from heap once (either used or cleaned as stale)

Total heap operations across all pushes: O(n)
Per-push amortized: O(log n) for heap operations, O(1) for cleanup

**Q: "Comparison with std::deque?"**

| Aspect | Dinner Plates | std::deque |
|--------|--------------|------------|
| Push | Leftmost available | Back only |
| Pop | Rightmost non-empty | Back only |
| Random access | popAtStack | O(1) |
| Memory | Heap per stack | Chunked |

Dinner plates allows more control over where elements go.
