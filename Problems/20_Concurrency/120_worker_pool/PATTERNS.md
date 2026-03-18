# Patterns to Recognize - Worker Pool

## Pattern Category
**Resource Pool** - Reuse expensive resources (threads) across many tasks.

## Recognition Triggers

1. **"Thread pool"** - Direct pattern name
2. **"Execute tasks concurrently with limit"** - Need bounded parallelism
3. **"Reuse threads"** - Avoid creation/destruction overhead
4. **"Executor service"** - Java terminology for same concept
5. **"Background task queue"** - Async task processing

## Mental Model

```
┌─────────────────────────────────────────────────────┐
│                    ThreadPool                        │
├─────────────────────────────────────────────────────┤
│  ┌────────────────────────────────────────────────┐ │
│  │              Task Queue                         │ │
│  │  [Task1] [Task2] [Task3] [Task4] ...           │ │
│  └──────────────────────┬─────────────────────────┘ │
│                         │                           │
│  ┌──────────┬───────────┼───────────┬─────────────┐ │
│  │  Thread  │  Thread   │  Thread   │  Thread     │ │
│  │    0     │    1      │    2      │    3        │ │
│  │ [busy]   │ [idle]    │ [busy]    │ [waiting]   │ │
│  └──────────┴───────────┴───────────┴─────────────┘ │
└─────────────────────────────────────────────────────┘
```

## Components

| Component | Purpose | Implementation |
|-----------|---------|----------------|
| Task Queue | Hold pending tasks | std::queue + mutex + cv |
| Worker Threads | Execute tasks | std::thread vector |
| Shutdown Flag | Signal termination | atomic<bool> |
| Task Wrapper | Type-erased callable | std::function<void()> |
| Future | Return results | std::future + std::promise |

## Key Design Decisions

### Task Type
```cpp
// Type-erased task (any callable returning void)
std::function<void()> task;

// To support return values, wrap with promise:
template<typename F>
auto submit(F&& f) -> std::future<decltype(f())> {
    auto promise = std::make_shared<std::promise<decltype(f())>>();
    auto future = promise->get_future();

    enqueue([promise, f]() {
        try {
            promise->set_value(f());
        } catch (...) {
            promise->set_exception(std::current_exception());
        }
    });

    return future;
}
```

### Shutdown Modes
- **Graceful**: Complete queued tasks, then stop
- **Immediate**: Discard queue, stop ASAP
- **Wait**: Block until all threads terminate

## Common Mistakes

1. **Not joining threads on destruction**: Resource leak
2. **Accessing queue without lock**: Data race
3. **Lost exceptions**: Must capture via promise
4. **Deadlock on shutdown**: Workers waiting on empty queue

## C++11 Specific Notes

```cpp
#include <thread>
#include <future>
#include <functional>
#include <queue>
#include <mutex>
#include <condition_variable>

class ThreadPool {
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex queueMutex;
    std::condition_variable cv;
    std::atomic<bool> stop{false};

public:
    ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i) {
            workers.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(queueMutex);
                        cv.wait(lock, [this] {
                            return stop || !tasks.empty();
                        });
                        if (stop && tasks.empty()) return;
                        task = std::move(tasks.front());
                        tasks.pop();
                    }
                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        stop = true;
        cv.notify_all();
        for (auto& t : workers) t.join();
    }
};
```

## Related Patterns

- Producer-Consumer: Pool is the consumer side
- Fan-Out/Fan-In: Pool can implement workers
- Object Pool: Same concept for other resources
