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

## What is a Mutex Under the Hood?

A mutex (mutual exclusion) is a synchronization primitive that ensures only one thread
executes a critical section at a time. At the hardware level:

**The atomic compare-and-swap (CAS) instruction:**
```
CAS(memory_location, expected_value, new_value):
    atomically:
        if *memory_location == expected_value:
            *memory_location = new_value
            return true
        else:
            return false
```

A simple mutex is built on this. The mutex holds an integer: 0 = unlocked, 1 = locked.

```
lock():
    while (!CAS(&state, 0, 1)):    // Try to change 0 → 1
        sleep_until_notified()      // OS puts thread to sleep

unlock():
    state = 0
    wake_one_sleeping_thread()      // OS wakes a waiter
```

On Linux, this is implemented via **futex** (fast userspace mutex). The uncontended case
(no other thread holds the lock) completes entirely in userspace — one atomic instruction,
no system call. Only when contention occurs does the kernel get involved to put the
thread to sleep.

**Why lock_guard vs unique_lock?**

Both are RAII wrappers that lock on construction and unlock on destruction. The difference:

- `lock_guard`: Cannot be unlocked/relocked manually. Lighter weight.
- `unique_lock`: Can be unlocked and relocked. Required by `condition_variable::wait()`
  because wait() must atomically release the lock and sleep — it needs the ability to
  unlock the mutex internally.

```cpp
std::lock_guard<std::mutex> lg(mtx);   // OK for simple critical sections
std::unique_lock<std::mutex> ul(mtx);  // Required for condition_variable::wait()
```

## How Condition Variables Work Internally

A condition variable provides two operations: **wait** and **notify**. The critical
property is that wait **atomically** releases the lock and puts the thread to sleep.

**Why atomicity matters:**

Without atomic release+sleep, there is a race condition (the **lost wakeup** problem):

```
Thread A (consumer):                Thread B (producer):
    lock(mutex)
    check: buffer empty? YES
    unlock(mutex)
                                        lock(mutex)
                                        add item to buffer
                                        signal(notEmpty)    // LOST! A not sleeping yet
                                        unlock(mutex)
    sleep()                        // A sleeps FOREVER — missed the signal
```

With atomic release+sleep:
```
Thread A (consumer):                Thread B (producer):
    lock(mutex)
    check: buffer empty? YES
    [atomically: unlock + sleep]   // Kernel guarantees no gap
                                        lock(mutex)
                                        add item to buffer
                                        signal(notEmpty)    // A is sleeping, gets woken
                                        unlock(mutex)
    [woken up, re-acquire lock]
    take item from buffer
```

The atomicity of unlock+sleep is what makes condition variables correct. This is why
the OS kernel is involved — userspace cannot implement this atomicity alone.

## Why Condition Variables Beat Busy-Waiting

### Without CV (busy-waiting):
```cpp
while (buffer.full()) { /* spin */ }  // Wastes CPU
```

### With CV:
```cpp
while (buffer.full()) cv.wait(lock);  // Thread sleeps, no CPU
```

Condition variables let threads sleep until signaled, freeing CPU for other work.

Busy-waiting burns CPU cycles doing nothing useful. On a single-core system, it can even
prevent the producer from running (the spinning consumer holds the CPU). Condition
variables use OS scheduling: the sleeping thread consumes zero CPU, and the kernel wakes
it only when signaled.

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
