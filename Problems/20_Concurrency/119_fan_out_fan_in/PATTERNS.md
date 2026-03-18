# Patterns to Recognize - Fan-Out / Fan-In

## Pattern Category
**Scatter-Gather** - Distribute work, collect results in parallel.

## Recognition Triggers

1. **"Process items in parallel"** - Fan-out distribution
2. **"Aggregate results from multiple sources"** - Fan-in collection
3. **"Map-reduce"** - Fan-out is map, fan-in is reduce
4. **"Parallel pipeline"** - Multi-stage processing
5. **"Batch processing with workers"** - Work distribution

## Mental Model

```
         ┌─────────┐
         │  Input  │
         └────┬────┘
              │ Fan-Out
    ┌─────────┼─────────┐
    ▼         ▼         ▼
┌───────┐ ┌───────┐ ┌───────┐
│Worker1│ │Worker2│ │Worker3│
└───┬───┘ └───┬───┘ └───┬───┘
    │         │         │
    └─────────┼─────────┘
              │ Fan-In
         ┌────▼────┐
         │ Results │
         └─────────┘
```

## Implementation Components

| Component | Purpose | C++11 Type |
|-----------|---------|------------|
| Input Queue | Hold tasks to distribute | std::queue + mutex |
| Worker Threads | Process tasks in parallel | std::thread |
| Output Queue | Collect results | std::queue + mutex + cv |
| Done Signal | Indicate completion | atomic<bool> or countdown |

## Key Design Decisions

### Work Distribution
- **Round-robin**: Simple but may be unbalanced
- **Work stealing**: Complex but better load balancing
- **Shared queue**: Workers pull from single queue (common)

### Result Collection
- **Completion order**: First finished, first collected
- **Submission order**: Requires tracking (more complex)
- **Aggregation**: Combine results (reduce phase)

## Common Mistakes

1. **Not handling worker failures**: Exception propagation
2. **Deadlock on shutdown**: Workers waiting on empty queue
3. **Race condition in result collection**: Need synchronization
4. **Memory leaks**: Dangling tasks if shutdown early

## C++11 Specific Notes

```cpp
// Input queue with shared access
std::queue<Task> inputQueue;
std::mutex inputMutex;
std::condition_variable inputCV;

// Output queue for results
std::queue<Result> outputQueue;
std::mutex outputMutex;

// Worker function
void worker() {
    while (true) {
        Task task;
        {
            std::unique_lock<std::mutex> lock(inputMutex);
            inputCV.wait(lock, []{ return !inputQueue.empty() || done; });
            if (done && inputQueue.empty()) return;
            task = inputQueue.front();
            inputQueue.pop();
        }
        Result result = process(task);
        {
            std::lock_guard<std::mutex> lock(outputMutex);
            outputQueue.push(result);
        }
    }
}
```

## Related Patterns

- Producer-Consumer: Simpler, one-to-one
- Pipeline: Sequential stages
- Thread Pool: Reusable workers
