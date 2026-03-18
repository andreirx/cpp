# Fan-Out / Fan-In - Solution

## The Core Insight

Fan-out/fan-in is essentially a parallel pipeline:
1. Single input stream
2. Multiple parallel workers
3. Single output stream

The key challenge is coordinating shutdown: workers need to know when there's no more input.

## Approach: Shared Queue with Poison Pills

### Architecture

```
┌───────────────────────────────────────────────────────────┐
│                        Main Thread                         │
│  - Submit tasks to input queue                            │
│  - Submit "done" signals (poison pills)                   │
│  - Collect results from output queue                      │
└───────────────────────────────────────────────────────────┘
            │                               ▲
            ▼                               │
┌─────────────────────┐         ┌─────────────────────┐
│    Input Queue      │         │   Output Queue      │
│  (tasks + poison)   │         │   (results)         │
└─────────────────────┘         └─────────────────────┘
            │                               ▲
      ┌─────┼─────┐               ┌─────────┼─────────┐
      ▼     ▼     ▼               │         │         │
   ┌────┐┌────┐┌────┐          ┌────┐   ┌────┐   ┌────┐
   │ W1 ││ W2 ││ W3 │─────────▶│ R1 │   │ R2 │   │ R3 │
   └────┘└────┘└────┘          └────┘   └────┘   └────┘
```

### Why Poison Pills?

Instead of complex shutdown logic, inject N "done" markers into input queue (one per worker). Each worker exits when it receives poison pill.

### Algorithm

**Submit Phase (Fan-Out):**
```
for each task:
    lock input queue
    enqueue task
    signal workers (notify_one)
```

**Worker Loop:**
```
loop:
    lock input queue
    wait until queue not empty
    dequeue item
    if item is poison pill: exit
    process item
    lock output queue
    enqueue result
```

**Collect Phase (Fan-In):**
```
for each expected result:
    lock output queue
    wait until queue not empty
    dequeue result
    add to results list
return results
```

## Complexity Analysis

**Submit:** O(N) where N = number of tasks
**Processing:** O(N × T / W) where T = task time, W = workers
**Collect:** O(N)

**Speedup:** Ideally W× with W workers (Amdahl's law limits apply)

## Load Balancing

With shared input queue, workers naturally load-balance:
- Fast workers process more tasks
- Slow workers process fewer
- No explicit assignment needed

Alternative: pre-assign tasks (worse balance, simpler code)

## Error Handling

Options:
1. **Fail-fast**: First exception kills all workers
2. **Collect errors**: Store exceptions alongside results
3. **Retry**: Re-queue failed tasks

For interviews, option 2 is often expected:
```cpp
struct Result {
    std::variant<Value, std::exception_ptr> data;
};
```

## Optimizations

1. **Batch submission**: Reduce lock contention
2. **Lock-free queues**: Higher throughput
3. **Work stealing**: Better load balance
4. **Bounded queues**: Backpressure

## Graceful Shutdown

```cpp
void shutdown() {
    // Inject poison pills
    for (int i = 0; i < numWorkers; ++i) {
        inputQueue.push(POISON_PILL);
    }
    inputCV.notify_all();

    // Wait for workers
    for (auto& t : workers) {
        t.join();
    }
}
```
