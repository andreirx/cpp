# Worker Pool (Thread Pool)

**Difficulty:** Medium-Hard
**Category:** Concurrency, Threading, Resource Management

## Problem Statement

Implement a reusable thread pool that manages a fixed number of worker threads.

The `ThreadPool` class should:
- `ThreadPool(int numThreads)` - Create pool with N worker threads
- `Future<R> submit(Callable<R> task)` - Submit task and get future for result
- `void shutdown()` - Stop accepting tasks and wait for completion
- `void shutdownNow()` - Stop immediately, discard pending tasks

Requirements:
1. Threads are created once and reused for multiple tasks
2. Tasks wait in queue when all threads are busy
3. Results can be retrieved via futures
4. Graceful and immediate shutdown options
5. Thread-safe task submission

## Constraints

- `1 <= numThreads <= 32`
- Tasks may throw exceptions (must be catchable via future)
- Pool must handle high task submission rates

## Examples

### Example 1
```
ThreadPool pool(4);  // 4 worker threads

// Submit tasks
auto f1 = pool.submit([](){ return expensive_computation(1); });
auto f2 = pool.submit([](){ return expensive_computation(2); });
auto f3 = pool.submit([](){ return expensive_computation(3); });
auto f4 = pool.submit([](){ return expensive_computation(4); });
auto f5 = pool.submit([](){ return expensive_computation(5); });

// f1-f4 start immediately (4 threads)
// f5 waits in queue

// Get results (blocks until ready)
int r1 = f1.get();  // Blocks until f1 completes
int r2 = f2.get();

pool.shutdown();  // Wait for all tasks to complete
```

## Key Interview Insight

Thread pools are fundamental for:
- Resource management (limiting concurrent threads)
- Amortizing thread creation cost
- Implementing executors/schedulers

Interviewers assess understanding of thread lifecycle, task queuing, and graceful shutdown.
