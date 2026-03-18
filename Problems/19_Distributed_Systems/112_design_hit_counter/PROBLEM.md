# Design Hit Counter

**Difficulty:** Medium
**LeetCode:** 362
**Category:** Sliding Window, Design, Queue

## Problem Statement

Design a hit counter which counts the number of hits received in the past 5 minutes (i.e., past 300 seconds).

Implement the `HitCounter` class:
- `HitCounter()` Initializes the hit counter system.
- `void hit(int timestamp)` Records a hit that happened at `timestamp` (in seconds). Several hits may happen at the same `timestamp`.
- `int getHits(int timestamp)` Returns the number of hits in the past 5 minutes from `timestamp` (i.e., [timestamp - 300 + 1, timestamp]).

## Constraints

- `1 <= timestamp <= 2 * 10^9`
- All calls are made in chronological order (timestamps are non-decreasing).
- At most `300` calls will be made to `hit` and `getHits`.

## Examples

### Example 1
```
Input:
["HitCounter", "hit", "hit", "hit", "getHits", "hit", "getHits", "getHits"]
[[], [1], [2], [3], [4], [300], [300], [301]]

Output:
[null, null, null, null, 3, null, 4, 3]

Explanation:
HitCounter counter = new HitCounter();
counter.hit(1);       // hit at second 1
counter.hit(2);       // hit at second 2
counter.hit(3);       // hit at second 3
counter.getHits(4);   // returns 3, hits at 1, 2, 3
counter.hit(300);     // hit at second 300
counter.getHits(300); // returns 4, hits at 1, 2, 3, 300
counter.getHits(301); // returns 3, hits at 2, 3, 300 (1 is now > 300 seconds ago)
```

## Key Interview Insight

This is a classic sliding window problem. The constraint "chronological order" allows optimizations. For concurrent systems, this maps directly to rate limiting and telemetry counting.
