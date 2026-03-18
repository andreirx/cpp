# Fan-Out / Fan-In Pattern

**Difficulty:** Medium
**Category:** Concurrency, Parallelism, Pipeline

## Problem Statement

Implement the Fan-Out/Fan-In concurrency pattern:

1. **Fan-Out**: Distribute work from a single source to multiple workers
2. **Fan-In**: Collect results from multiple workers into a single destination

The `Pipeline` class should:
- `Pipeline(int numWorkers)` - Create pipeline with N worker threads
- `void submit(Task task)` - Submit a task for parallel processing
- `std::vector<Result> collect()` - Wait for and collect all results

Requirements:
1. Tasks are distributed among workers (load balancing)
2. Results are collected in completion order (not submission order)
3. All workers run concurrently
4. Graceful shutdown when all tasks complete

## Constraints

- `1 <= numWorkers <= 16`
- Tasks may have varying execution times
- Results must be collected without data races

## Examples

### Example 1
```
Workers: 3
Tasks: [A, B, C, D, E]  (each takes random time)

Fan-Out phase:
  Worker 0: takes A, D
  Worker 1: takes B, E
  Worker 2: takes C

Execution (parallel):
  Worker 0: processing A...
  Worker 1: processing B...
  Worker 2: processing C...
  Worker 2: done C (finished first)
  Worker 1: done B
  Worker 0: done A
  Worker 0: processing D...
  Worker 1: processing E...
  ...

Fan-In phase:
  Results collected: [C, B, A, E, D] (completion order)
```

## Key Interview Insight

This pattern is fundamental for:
- Parallel data processing
- Map-reduce implementations
- Batch job processing

Interviewers assess understanding of work distribution, result aggregation, and thread coordination.
