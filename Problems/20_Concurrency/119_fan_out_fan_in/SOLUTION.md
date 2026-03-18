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

### What is a Poison Pill?

A poison pill is a **sentinel value** sent through the same channel as normal data to signal
that no more data will follow. The receiver checks each item: if it's a poison pill, it
shuts down; otherwise, it processes the item normally.

**Why use the data channel for shutdown signals?**

The alternative is a separate `done` flag checked in the worker loop. But this creates a
race condition: the worker might check `done` (false), then block on an empty queue, then
the main thread sets `done` (true), but the worker is already sleeping and never re-checks.
You'd need to pair the flag with `notify_all()` — which works but requires careful ordering.

Poison pills avoid this entirely: the shutdown signal travels through the same queue as
data, so it's impossible for a worker to "miss" it. If the worker is blocked waiting for
data, the poison pill IS data — it wakes the worker up.

**One pill per worker:** Each worker consumes exactly one pill and exits. With N workers,
inject N pills. This guarantees all workers terminate.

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

**Speedup:** Ideally W× with W workers, but limited by **Amdahl's law**:

If fraction `p` of the work is parallelizable and fraction `(1-p)` is sequential:
```
Speedup = 1 / ((1 - p) + p/W)
```
With W → infinity, speedup → 1/(1-p). If 10% of work is sequential, maximum speedup
is 10×, no matter how many workers. The sequential fraction (submitting tasks, collecting
results, queue contention) sets a hard ceiling on parallelism.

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
