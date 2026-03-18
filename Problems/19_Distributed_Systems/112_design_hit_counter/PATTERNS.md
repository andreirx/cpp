# Patterns to Recognize - Design Hit Counter

## Pattern Category
**Sliding Window Counter** - Count events in a rolling time window.

## Recognition Triggers

1. **"Past X seconds/minutes"** - Time-based sliding window
2. **"Hit counter"** - Classic pattern name
3. **"Rate limiting"** - Same underlying concept
4. **"Rolling count"** - Sliding window aggregation

## Mental Model

```
Timeline: |--300 seconds--|
          └── count hits in this window ──┘

As time advances:
  - Old hits "fall off" the left edge
  - New hits enter on the right edge
  - Window slides forward
```

## Approaches

| Approach | hit() | getHits() | Space |
|----------|-------|-----------|-------|
| Queue | O(1) | O(n) | O(n) |
| Circular Array | O(1) | O(300) | O(300) |
| Binary Search | O(1) | O(log n) | O(n) |

## Queue Approach (Simple)

```cpp
queue<int> hits;

void hit(int timestamp) {
    hits.push(timestamp);
}

int getHits(int timestamp) {
    while (!hits.empty() && hits.front() <= timestamp - 300) {
        hits.pop();  // Remove expired
    }
    return hits.size();
}
```

## Circular Array Approach (Optimal Space)

```cpp
int timestamps[300];  // Store last hit time at each slot
int counts[300];      // Count of hits at that time

void hit(int timestamp) {
    int idx = timestamp % 300;
    if (timestamps[idx] != timestamp) {
        timestamps[idx] = timestamp;
        counts[idx] = 1;
    } else {
        counts[idx]++;
    }
}

int getHits(int timestamp) {
    int total = 0;
    for (int i = 0; i < 300; ++i) {
        if (timestamp - timestamps[i] < 300) {
            total += counts[i];
        }
    }
    return total;
}
```

## Common Mistakes

1. **Off-by-one errors**: Window is [t-299, t] or [t-300+1, t]
2. **Not handling same timestamp**: Multiple hits at same second
3. **Expired check**: Must check on getHits, not just hit

## C++11 Specific Notes

```cpp
// Using deque for efficient front removal
std::deque<int> hits;

// Using array for circular buffer
std::array<int, 300> timestamps{};
std::array<int, 300> counts{};
```

## Related Problems

- Logger Rate Limiter (LC 359)
- Moving Average from Data Stream (LC 346)
- Sliding Window Maximum (LC 239)
