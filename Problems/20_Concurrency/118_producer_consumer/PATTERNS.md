# Patterns to Recognize - Producer-Consumer

## Pattern Category
**Blocking Queue / Bounded Buffer** - Synchronization between threads with capacity limits.

## Recognition Triggers

1. **"Multiple threads sharing data"** - Need thread safety
2. **"Wait when full/empty"** - Blocking synchronization
3. **"Producer-consumer"** - Classic pattern name
4. **"Bounded buffer"** - Fixed capacity with blocking
5. **"Event queue", "work queue"** - Variations of same pattern

## Mental Model

```
Mutex protects: buffer, count
Condition notFull: signaled when item removed (space available)
Condition notEmpty: signaled when item added (data available)

produce(item):
    lock(mutex)
    while (full) wait(notFull)   // Wait for space
    add item
    signal(notEmpty)             // Wake up waiting consumers
    unlock(mutex)

consume():
    lock(mutex)
    while (empty) wait(notEmpty) // Wait for data
    remove item
    signal(notFull)              // Wake up waiting producers
    unlock(mutex)
    return item
```

## Key Synchronization Primitives

| Primitive | C++11 | Purpose |
|-----------|-------|---------|
| Mutex | std::mutex | Protect shared state |
| Lock Guard | std::lock_guard | RAII lock (scoped) |
| Unique Lock | std::unique_lock | Needed for condition wait |
| Condition Variable | std::condition_variable | Block/signal threads |

## Why While Loop (Not If)?

```cpp
// WRONG - may have spurious wakeup
if (buffer.empty()) cv.wait(lock);

// CORRECT - re-check condition after wakeup
while (buffer.empty()) cv.wait(lock);
```

Spurious wakeups are allowed by POSIX. The condition might not be true even after wakeup.

## Common Mistakes

1. **Using lock_guard with condition_variable**: Need unique_lock
2. **Signaling outside lock**: Generally safe but can miss wakeups
3. **Forgetting to check condition after wait**: Spurious wakeup bug
4. **Not using notify_all when needed**: Multiple waiters might need waking

## C++11 Specific Notes

```cpp
#include <mutex>
#include <condition_variable>
#include <queue>

std::mutex mtx;
std::condition_variable cvNotFull, cvNotEmpty;
std::queue<int> buffer;

void produce(int item) {
    std::unique_lock<std::mutex> lock(mtx);
    cvNotFull.wait(lock, [this]{ return buffer.size() < capacity; });
    buffer.push(item);
    cvNotEmpty.notify_one();
}

int consume() {
    std::unique_lock<std::mutex> lock(mtx);
    cvNotEmpty.wait(lock, [this]{ return !buffer.empty(); });
    int item = buffer.front();
    buffer.pop();
    cvNotFull.notify_one();
    return item;
}
```

## Related Patterns

- Thread Pool (uses bounded queue internally)
- Semaphore (can implement bounded buffer with counting semaphores)
- Read-Write Lock (different access patterns)
