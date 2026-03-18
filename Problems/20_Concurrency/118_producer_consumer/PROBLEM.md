# Producer-Consumer with Bounded Buffer

**Difficulty:** Medium
**Category:** Concurrency, Threading, Synchronization

## Problem Statement

Implement a thread-safe bounded buffer that supports multiple producer and consumer threads.

The `BoundedBuffer` class should:
- `BoundedBuffer(int capacity)` - Initialize buffer with given capacity
- `void produce(int item)` - Add item to buffer. Block if buffer is full.
- `int consume()` - Remove and return item from buffer. Block if buffer is empty.

Requirements:
1. Thread-safe: Multiple producers and consumers can operate concurrently
2. Blocking: Producers wait when full, consumers wait when empty
3. FIFO ordering: Items consumed in order they were produced
4. No busy waiting: Use condition variables, not spin locks

## Constraints

- `1 <= capacity <= 1000`
- Items are integers
- Up to 10 producer threads
- Up to 10 consumer threads
- Total operations: up to 10^6

## Examples

### Example 1
```
Buffer capacity: 3
Operations:
  Producer 1: produce(1)  → buffer: [1]
  Producer 2: produce(2)  → buffer: [1, 2]
  Consumer 1: consume()   → returns 1, buffer: [2]
  Producer 1: produce(3)  → buffer: [2, 3]
  Producer 2: produce(4)  → buffer: [2, 3, 4]
  Producer 1: produce(5)  → BLOCKS (buffer full)
  Consumer 2: consume()   → returns 2, buffer: [3, 4]
  Producer 1: produce(5)  → UNBLOCKS, buffer: [3, 4, 5]
```

## Key Interview Insight

This is the classic concurrency problem. Interviewers want to see:
1. Proper mutex usage to protect shared state
2. Condition variables for signaling (not busy-wait)
3. Understanding of spurious wakeups (while loop, not if)
4. Awareness of deadlock prevention
