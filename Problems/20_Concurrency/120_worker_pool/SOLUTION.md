# Worker Pool - Solution

## The Core Insight

A thread pool is essentially:
1. **Pre-created threads** that wait for work
2. **Task queue** that holds pending work
3. **Coordination** to assign tasks to threads

The key insight: threads don't exit after completing a task. They loop back to get the next task.

## Approach: Queue + Condition Variable

### Architecture

```
submit(task):
    lock queue
    push task
    notify one worker

worker loop:
    lock queue
    wait for task or shutdown
    if shutdown and empty: exit
    pop task
    unlock queue
    execute task
    loop back
```

### Why Condition Variable?

Workers need to sleep efficiently when queue is empty. Condition variable lets them wake up only when:
1. New task arrives (notify_one)
2. Shutdown requested (notify_all)

### Returning Results with Future/Promise

```cpp
template<typename F>
auto submit(F&& f) -> std::future<decltype(f())> {
    using ReturnType = decltype(f());

    auto promise = std::make_shared<std::promise<ReturnType>>();
    auto future = promise->get_future();

    auto task = [promise, f = std::forward<F>(f)]() {
        try {
            promise->set_value(f());
        } catch (...) {
            promise->set_exception(std::current_exception());
        }
    };

    {
        std::lock_guard<std::mutex> lock(queueMutex);
        tasks.push(std::move(task));
    }
    cv.notify_one();

    return future;
}
```

## Shutdown Strategies

### Graceful Shutdown
```cpp
void shutdown() {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stop = true;
    }
    cv.notify_all();

    for (auto& t : workers) {
        t.join();  // Wait for queue to drain
    }
}
```

Workers continue processing queue until empty, then exit.

### Immediate Shutdown
```cpp
void shutdownNow() {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stop = true;
        while (!tasks.empty()) tasks.pop();  // Discard pending
    }
    cv.notify_all();

    for (auto& t : workers) {
        t.join();
    }
}
```

## Complexity Analysis

**submit():** O(1)
- Lock, push, notify

**Task execution:** O(task work)
- No pool overhead

**shutdown():** O(remaining tasks)
- Must complete queue

**Memory:** O(numThreads + queueSize)

## Thread Safety

All shared state protected:
- `tasks` queue: protected by `queueMutex`
- `stop` flag: atomic or protected by mutex
- Worker threads: independent execution

## Exception Handling

Tasks may throw. Options:
1. **Catch in worker**: Log and continue (production)
2. **Propagate via future**: Caller gets exception
3. **Terminate**: Bad for pools

Our implementation uses option 2: exceptions stored in promise.

## Sizing the Pool

Rules of thumb:
- **CPU-bound**: numThreads = numCores
- **I/O-bound**: numThreads = numCores × (1 + waitTime/computeTime)
- **Mixed**: Profile and tune

Too few threads: CPU idle during I/O
Too many threads: Context switch overhead, memory pressure

## Advanced Features

1. **Priority queue**: Tasks have priority
2. **Work stealing**: Threads steal from others
3. **Dynamic sizing**: Grow/shrink based on load
4. **Scheduled execution**: Delay or periodic tasks
5. **Named threads**: For debugging
