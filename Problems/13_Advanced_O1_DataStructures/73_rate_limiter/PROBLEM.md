# Rate Limiter

## Problem Statement
Design a rate limiter that supports:

- **RateLimiter(int maxRequests, int windowSizeMs)**: Initialize with max requests per sliding window
- **bool shouldAllow(string clientId, int timestampMs)**: Return true if request is allowed, false if rate limited

## Constraints
- 1 <= maxRequests <= 1000
- 1 <= windowSizeMs <= 60000 (1 minute max)
- 0 <= timestampMs <= 10^9
- Timestamps are non-decreasing within each client
- Up to 10^5 operations

## Examples

### Example 1: maxRequests=3, windowSizeMs=1000
```
shouldAllow("user1", 0)     → true   (1st request)
shouldAllow("user1", 100)   → true   (2nd request)
shouldAllow("user1", 200)   → true   (3rd request)
shouldAllow("user1", 300)   → false  (4th in 1s window, rejected)
shouldAllow("user1", 1001)  → true   (1st request expired)
shouldAllow("user2", 0)     → true   (different user)
```

### Example 2: maxRequests=2, windowSizeMs=500
```
shouldAllow("api", 0)       → true
shouldAllow("api", 200)     → true
shouldAllow("api", 400)     → false  (still in window)
shouldAllow("api", 501)     → true   (first expired)
```

## Key Insights

1. **Per-Client Tracking**: Each client has independent rate limit
2. **Sliding Window**: Not fixed intervals, but relative to each request
3. **Queue for Timestamps**: Store recent request times, evict old ones
4. **O(1) Amortized**: Each timestamp pushed once, popped once

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| shouldAllow | O(1) amortized | O(maxRequests * clients) |

## Design Variations

### Fixed Window
- Simpler but bursty at boundaries
- Reset count at fixed intervals

### Sliding Window Log
- Store all timestamps (this problem)
- Most accurate but more memory

### Sliding Window Counter
- Approximate using current + previous window
- Less memory, slightly less accurate

### Token Bucket
- Tokens regenerate over time
- Allows bursts up to bucket size

### Leaky Bucket
- Requests processed at fixed rate
- Excess requests queued or dropped

## Related Problems
- Design Hit Counter - Similar timestamp tracking
- Logger Rate Limiter - Simpler per-message limiting
- LRU Cache - Per-key state management
