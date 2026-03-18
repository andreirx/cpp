# Design Hit Counter - Solution

## The Core Insight

We need to count events in a sliding time window. The key constraint "chronological order" means we never need to insert old timestamps, simplifying the implementation.

## Approach 1: Queue (Simple)

Store each hit timestamp in a queue. For getHits, remove expired entries from front, return size.

```cpp
class HitCounter {
    queue<int> hits;

public:
    void hit(int timestamp) {
        hits.push(timestamp);
    }

    int getHits(int timestamp) {
        while (!hits.empty() && hits.front() <= timestamp - 300) {
            hits.pop();
        }
        return hits.size();
    }
};
```

**Complexity:**
- hit: O(1)
- getHits: O(n) worst case (clearing old hits)
- Space: O(n) where n = hits in 300 seconds

## Approach 2: Circular Array (Optimal)

### What is a Circular Buffer?

A circular buffer (ring buffer) is a fixed-size array where the write position wraps around
to the beginning when it reaches the end. It uses **modular arithmetic** (`index % size`)
to map an unbounded sequence of positions onto a fixed set of slots.

```
Logical timeline:    ... 298  299  300  301  302  303 ...
Array index:         ... 298  299    0    1    2    3 ...
                                   ↑ wraps around
```

**Why it works:** At any moment, we only care about the last W events (here W=300 seconds).
Events older than W are irrelevant. A circular buffer of size W naturally overwrites old
data as new data arrives — no explicit deletion needed.

**The staleness check:** When we read slot `i`, the stored timestamp tells us WHEN that
slot was last written. If `current_time - stored_timestamp >= W`, the data is stale (from
a previous cycle through the buffer) and should be ignored. This is cheaper than explicitly
clearing old entries.

**Key insight**: At most 300 distinct seconds matter. Use `timestamp % 300` as index.

```cpp
class HitCounter {
    int timestamps[300] = {0};
    int counts[300] = {0};

public:
    void hit(int timestamp) {
        int idx = timestamp % 300;
        if (timestamps[idx] != timestamp) {
            // New second at this slot
            timestamps[idx] = timestamp;
            counts[idx] = 1;
        } else {
            // Same second, increment
            counts[idx]++;
        }
    }

    int getHits(int timestamp) {
        int total = 0;
        for (int i = 0; i < 300; ++i) {
            // Only count if not expired
            if (timestamp - timestamps[i] < 300) {
                total += counts[i];
            }
        }
        return total;
    }
};
```

**Complexity:**
- hit: O(1)
- getHits: O(300) = O(1) since window size is constant
- Space: O(300) = O(1)

## Why Circular Array Works

```
timestamp = 301
idx = 301 % 300 = 1

timestamps[1] might have old value (e.g., 1 from 300 seconds ago)
301 - 1 = 300, which is >= 300, so it's expired

If timestamps[1] = 301 (current), 301 - 301 = 0 < 300, so it counts
```

The modular arithmetic naturally handles wraparound.

## Edge Cases

1. **Multiple hits same second**: Count accumulates
2. **Large gap between hits**: Old counts become stale
3. **First call is getHits**: Returns 0 (no hits yet)

## Thread-Safe Version

For production use:
```cpp
class HitCounterThreadSafe {
    std::mutex mtx;
    int timestamps[300] = {0};
    std::atomic<int> counts[300] = {};

public:
    void hit(int timestamp) {
        std::lock_guard<std::mutex> lock(mtx);
        int idx = timestamp % 300;
        if (timestamps[idx] != timestamp) {
            timestamps[idx] = timestamp;
            counts[idx] = 1;
        } else {
            counts[idx]++;
        }
    }
    // ...
};
```

## Scaling Considerations

For distributed systems:
1. **Redis ZSET**: Store (timestamp, hitId), use ZCOUNT for range
2. **Time bucketing**: Count per minute, aggregate on read
3. **Approximate counting**: HyperLogLog for unique count
