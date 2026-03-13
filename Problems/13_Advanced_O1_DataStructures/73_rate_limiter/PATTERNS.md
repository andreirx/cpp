# Rate Limiter - Patterns

## Pattern Category
**Sliding Window with Queue**

## Core Pattern: Per-Client Timestamp Queue

```cpp
class RateLimiter {
    int maxRequests;
    int windowMs;
    std::unordered_map<std::string, std::queue<int>> clientTimestamps;
};
```

## Pattern: Evict-Then-Check

```cpp
bool shouldAllow(const std::string& clientId, int timestamp) {
    auto& q = clientTimestamps[clientId];

    // Evict expired timestamps
    int windowStart = timestamp - windowMs;
    while (!q.empty() && q.front() <= windowStart) {
        q.pop();
    }

    // Check capacity
    if (q.size() < maxRequests) {
        q.push(timestamp);
        return true;
    }
    return false;
}
```

## Pattern: Boundary Condition

Note: `q.front() <= windowStart` means "strictly outside window".
If window is `[timestamp - windowMs, timestamp]`, then `windowStart` is exclusive.

Example: windowMs=1000, timestamp=1001
- windowStart = 1
- Request at t=1 is expired (1 <= 1)
- Request at t=2 is valid (2 > 1)

## Detection Signals

1. **Rate limiting keywords**: "requests per second", "throttle", "quota"
2. **Time-based expiry**: "within X seconds/minutes"
3. **Per-entity tracking**: "per user", "per IP", "per API key"
4. **Allow/deny decision**: Binary outcome based on history

## Data Structure Choices

| Structure | Use Case |
|-----------|----------|
| `queue<int>` | Timestamps in order, FIFO eviction |
| `deque<int>` | Same as queue, also allows back access |
| `multiset<int>` | If need to remove arbitrary timestamps |
| `vector<int>` | Fixed window with circular buffer |

## Interview Variations

### Variation 1: Distributed rate limiting
```cpp
// Use Redis MULTI/EXEC for atomic check-and-increment
// Or distributed token bucket with coordination
```

### Variation 2: Different limits per endpoint
```cpp
std::unordered_map<std::string, RateLimiter> endpointLimiters;
```

### Variation 3: Burst allowance
```cpp
// Token bucket: allow burst up to maxTokens
// Tokens regenerate at rate tokens/second
```

### Variation 4: Priority queues
```cpp
// Premium users get higher limits
// Or reserve capacity for critical requests
```

## Common Mistakes

1. **Off-by-one in window boundary**: `<` vs `<=` for expiry
2. **Not handling first request**: Empty queue case
3. **Integer overflow**: Large timestamps
4. **Memory leak**: Not evicting old clients

## Mental Model

Think of a **nightclub with capacity**:
- Each client is a separate entrance line
- Bouncer tracks last N entries per person
- Old entries "expire" after time window
- If recent entries < capacity, allow in

## Production Considerations

### Memory Management
```cpp
// Periodically clean up inactive clients
void cleanup(int currentTime) {
    for (auto it = clientTimestamps.begin(); it != clientTimestamps.end(); ) {
        if (it->second.empty()) {
            it = clientTimestamps.erase(it);
        } else {
            ++it;
        }
    }
}
```

### Thread Safety
```cpp
// Per-client mutex or lock-free queue
std::unordered_map<std::string, std::mutex> clientLocks;
```

### Distributed Systems
```
- Redis INCR with EXPIRE for simple counting
- Lua scripts for atomic sliding window
- Consistent hashing for client-to-server mapping
```

## Algorithm Comparison

| Algorithm | Pros | Cons |
|-----------|------|------|
| Fixed Window | Simple, O(1) | Burst at boundaries |
| Sliding Log | Accurate | Memory for all timestamps |
| Sliding Counter | Low memory | Approximate |
| Token Bucket | Handles bursts | More complex |
| Leaky Bucket | Smooth output | May queue/drop |
