# Producer-Consumer - Solution

## The Core Insight

Two synchronization needs:
1. **Mutual exclusion**: Only one thread modifies buffer at a time
2. **Condition synchronization**: Wait when buffer is full/empty

Mutex handles #1. Condition variables handle #2 without busy-waiting.

## Approach: Mutex + Two Condition Variables

### Data Structures

```
buffer: queue<int>       // The actual data
capacity: int            // Maximum size
mtx: mutex               // Protects all shared state
notFull: condition_var   // Signaled when space available
notEmpty: condition_var  // Signaled when data available
```

### Produce Algorithm

```
1. Acquire lock
2. While buffer is full:
   - Wait on notFull (releases lock, blocks)
   - Re-acquire lock on wakeup
3. Add item to buffer
4. Notify one consumer (signal notEmpty)
5. Release lock
```

### Consume Algorithm

```
1. Acquire lock
2. While buffer is empty:
   - Wait on notEmpty (releases lock, blocks)
   - Re-acquire lock on wakeup
3. Remove item from buffer
4. Notify one producer (signal notFull)
5. Release lock
6. Return item
```

## Why Condition Variables?

### Without CV (busy-waiting):
```cpp
while (buffer.full()) { /* spin */ }  // Wastes CPU
```

### With CV:
```cpp
while (buffer.full()) cv.wait(lock);  // Thread sleeps, no CPU
```

Condition variables let threads sleep until signaled, freeing CPU for other work.

## Why While Loop?

1. **Spurious wakeups**: POSIX allows CV to wake without signal
2. **Multiple consumers**: Another consumer might grab the item first
3. **Correctness**: Always verify condition after wakeup

```cpp
// Thread A and B both waiting for item
// Producer adds one item, calls notify_all
// A wakes first, takes item
// B wakes, buffer now empty again
// B must re-check and re-wait
```

## notify_one vs notify_all

- `notify_one`: Wake one waiting thread (more efficient)
- `notify_all`: Wake all waiting threads (needed when condition benefits multiple)

For producer-consumer, `notify_one` is sufficient because:
- One new item satisfies one consumer
- One new space satisfies one producer

## Complexity Analysis

**produce():**
- Time: O(1) amortized (queue operations)
- Blocking: Up to infinite if no consumer

**consume():**
- Time: O(1) amortized
- Blocking: Up to infinite if no producer

**Memory:** O(capacity)

## Deadlock Prevention

This pattern avoids deadlock because:
1. Only one mutex (no ordering issues)
2. Wait releases lock (no holding while waiting)
3. Signal happens inside lock (no lost wakeups)

## Extended: Shutdown

For graceful shutdown, add a `done` flag:
```cpp
void shutdown() {
    lock_guard<mutex> lock(mtx);
    done = true;
    notEmpty.notify_all();  // Wake all consumers to exit
}
```

Consumers check `done` in their wait condition.
