# Rate Limiter - Solution

## The Core Insight

**Sliding Window Log**: Track request timestamps per client. On each request, evict expired timestamps, then check if under limit.

## Data Structure Design

```cpp
unordered_map<string, queue<int>> clientRequests;
// client → queue of timestamps in current window
int maxRequests;
int windowMs;
```

## Operations

### ShouldAllow(clientId, timestamp)

```
1. Get client's timestamp queue
2. Evict expired timestamps (timestamp - windowMs or older)
3. If queue.size() < maxRequests:
   a. Add current timestamp
   b. Return true (allowed)
4. Return false (rate limited)
```

## Complexity Analysis

**ShouldAllow: O(1) amortized**
- Each timestamp pushed once, popped once
- Per-request work is O(1) average

**Space: O(maxRequests × clients)**

## C++ Implementation

```cpp
class RateLimiter {
    int maxRequests, windowMs;
    unordered_map<string, queue<int>> clientRequests;

public:
    RateLimiter(int maxReq, int windowSize)
        : maxRequests(maxReq), windowMs(windowSize) {}

    bool shouldAllow(const string& clientId, int timestamp) {
        auto& q = clientRequests[clientId];

        // Evict expired requests
        int windowStart = timestamp - windowMs;
        while (!q.empty() && q.front() <= windowStart) {
            q.pop();
        }

        // Check limit
        if (q.size() < maxRequests) {
            q.push(timestamp);
            return true;
        }
        return false;
    }
};
```

## Walkthrough Example

```
RateLimiter(3, 1000)  // 3 requests per 1000ms

shouldAllow("user1", 0)    → q=[], size<3 → push 0, return true
shouldAllow("user1", 100)  → q=[0], size<3 → push 100, return true
shouldAllow("user1", 200)  → q=[0,100], size<3 → push 200, return true
shouldAllow("user1", 300)  → q=[0,100,200], size=3 → return false (limited)
shouldAllow("user1", 1001) → evict 0 (≤1001-1000=1)
                          → q=[100,200], size<3 → push 1001, return true
```

## Alternative: Token Bucket

A token bucket generates tokens at a fixed rate and stores them up to a maximum
(the bucket capacity). Each request consumes one token. If no tokens remain, the
request is rejected.

```
Time 0:   bucket = [●●●●●]  (5 tokens, full)
Request → bucket = [●●●●○]  (consume 1, allow)
Request → bucket = [●●●○○]  (consume 1, allow)
Request → bucket = [●●○○○]  (consume 1, allow)
Time 1:   bucket = [●●●○○]  (refill 1 token)
Request → bucket = [●●○○○]  (consume 1, allow)
Request → bucket = [●○○○○]  (consume 1, allow)
Request → bucket = [○○○○○]  (consume 1, allow)
Request → REJECT             (0 tokens left)
Time 2:   bucket = [●○○○○]  (refill 1 token)
```

**Key property:** Burst tolerance. If a client is idle, tokens accumulate (up to
the bucket capacity). Then the client can send a burst of requests equal to the
accumulated tokens. After the burst, they're rate-limited to the refill rate.

**Two tuning parameters:**
- **Refill rate** = sustained throughput (e.g., 10 requests/second)
- **Bucket capacity** = maximum burst size (e.g., 50 requests)

```cpp
struct Bucket {
    double tokens;
    int64_t lastRefill;
};

bool shouldAllow(clientId, timestamp) {
    refill tokens based on time elapsed
    if (tokens >= 1) {
        tokens -= 1
        return true
    }
    return false
}
```

## Alternative: Fixed Window

Simpler but less accurate at window boundaries:

```cpp
unordered_map<string, pair<int, int>> clientWindow;  // (window_start, count)

bool shouldAllow(clientId, timestamp) {
    int windowStart = timestamp / windowMs * windowMs;
    auto& [start, count] = clientWindow[clientId];

    if (start != windowStart) {
        start = windowStart;
        count = 0;
    }

    if (count < maxRequests) {
        count++;
        return true;
    }
    return false;
}
```

Burst at window boundaries: 2× requests possible at transition.

## Alternative: Sliding Window Counter

A hybrid of fixed window and sliding window log. Instead of tracking individual
timestamps (expensive memory), keep counts for the current and previous fixed
windows, then estimate the sliding window count using a weighted average.

```
Window size = 60 seconds
Previous window [0, 60): 42 requests
Current window [60, 120): 18 requests
Current time: t = 75 (15 seconds into current window)

Overlap of sliding window with previous fixed window:
  fraction = 1 - (elapsed in current window / window size)
           = 1 - (15 / 60) = 0.75

Estimated count = prev_count × fraction + current_count
                = 42 × 0.75 + 18 = 31.5 + 18 = 49.5

If limit = 50: allow (49.5 < 50)
```

**Why it works:** The weighted average assumes requests in the previous window
were uniformly distributed. If 42 requests occurred uniformly across the previous
60 seconds, then 75% of that window (the 45 seconds that overlap with our sliding
window) contained approximately 42 × 0.75 = 31.5 requests.

**Accuracy:** Cloudflare measured this approximation at 99.97% accuracy against
exact sliding window counts under real-world traffic patterns. The error comes
from the uniformity assumption — if previous-window requests were clustered at
the beginning or end, the estimate deviates.

**Memory:** O(1) per client — just two counters and a window-start timestamp.
Compared to sliding window log which stores every individual timestamp.

```cpp
struct ClientWindow {
    int prevCount;
    int currCount;
    int64_t windowStart;
};

bool shouldAllow(const string& clientId, int64_t timestamp) {
    auto& w = clients[clientId];
    int64_t currentWindow = timestamp / windowMs * windowMs;

    if (currentWindow != w.windowStart) {
        // Rolled into new window
        if (currentWindow - w.windowStart == windowMs) {
            w.prevCount = w.currCount;  // Previous becomes prev
        } else {
            w.prevCount = 0;  // More than one window gap
        }
        w.currCount = 0;
        w.windowStart = currentWindow;
    }

    double elapsed = timestamp - currentWindow;
    double weight = 1.0 - elapsed / windowMs;
    double estimatedCount = w.prevCount * weight + w.currCount;

    if (estimatedCount < maxRequests) {
        w.currCount++;
        return true;
    }
    return false;
}
```

## Alternative: Leaky Bucket

A leaky bucket processes requests at a **fixed output rate**, regardless of input
burstiness. Conceptually: requests enter a queue (the bucket), and the queue drains
at a constant rate. If the queue is full, new requests are rejected.

```
Incoming requests (bursty):     ●●●●●  ●  ●●●     ●●
                                  ↓
                            ┌──────────┐
                            │ ●●●●●●●  │  ← Queue (bucket), max capacity = 10
                            └────┬─────┘
                                 ↓
Outgoing (constant rate):   ● . ● . ● . ● . ● .   ← 1 request every 100ms
```

**Difference from token bucket:**

| Aspect | Token Bucket | Leaky Bucket |
|--------|-------------|-------------|
| Bursts allowed? | Yes (up to token count) | No (output is always smooth) |
| Output rate | Bursty (matches input when tokens available) | Constant |
| Storage | Counter (tokens) | Queue (pending requests) |
| Rejected requests | Immediate rejection | Can queue for later processing |

**When to use leaky bucket:** When you need smooth, predictable output. Example:
an API gateway that must send requests to a downstream service at exactly 100
requests/second, no spikes. Incoming bursts are absorbed by the queue and released
at the fixed rate.

**When to use token bucket:** When bursts are acceptable. Example: a user-facing
API where occasional bursts are fine as long as the average rate stays within limits.

## Comparison

| Algorithm | Accuracy | Memory | Complexity |
|-----------|----------|--------|------------|
| Sliding Log | Exact | O(window × rate) | O(1) amortized |
| Fixed Window | Approximate | O(1) per client | O(1) |
| Token Bucket | Burst-friendly | O(1) per client | O(1) |
| Sliding Counter | Weighted avg | O(1) per client | O(1) |

## Production Considerations

- **Distributed**: Use Redis with Lua scripts for atomicity
- **Memory cleanup**: Periodically remove inactive clients
- **Graceful degradation**: Queue instead of reject
- **Backpressure**: Return retry-after header

---

# TECH LEAD ESCALATION

## The Interview Trap: Queue Memory Growth

**Problem: Idle clients keep memory allocated**

```cpp
unordered_map<string, queue<int>> clientRequests;

// Client "user123" makes 100 requests, then goes inactive
// Queue still holds timestamps until they expire
// If window = 1 hour, memory held for 1 hour
```

**Production solution: Lazy cleanup + LRU eviction**

```cpp
class RateLimiterWithCleanup {
    unordered_map<string, queue<int>> clientRequests;
    unordered_map<string, int> lastAccess;  // For LRU
    list<string> lruOrder;
    size_t maxClients = 100000;

    bool shouldAllow(const string& clientId, int timestamp) {
        // Update LRU
        lastAccess[clientId] = timestamp;
        moveToFront(clientId);

        // Evict oldest clients if over limit
        while (clientRequests.size() > maxClients) {
            string oldest = lruOrder.back();
            lruOrder.pop_back();
            clientRequests.erase(oldest);
            lastAccess.erase(oldest);
        }

        // Normal rate limit logic...
    }
};
```

## Memory Layout: Queue Overhead

**std::queue<int> internals:**
```
queue<int> wraps deque<int>
deque: array of pointers to fixed-size blocks
Each block: 512 bytes (128 ints on 64-bit)

For window=1000ms, rate=10 req/sec:
- Max 10 timestamps per client
- But deque block holds 128 → 90% waste
```

**Production optimization: Circular buffer**

```cpp
class CircularRateLimiter {
    struct ClientData {
        int timestamps[100];  // Fixed-size circular buffer
        int head = 0, tail = 0;
        int count = 0;
    };

    unordered_map<string, ClientData> clients;

    void addTimestamp(ClientData& cd, int ts) {
        cd.timestamps[cd.tail] = ts;
        cd.tail = (cd.tail + 1) % 100;
        if (cd.count < 100) cd.count++;
        else cd.head = (cd.head + 1) % 100;
    }
};
```

Fixed memory per client, no heap allocation per request.

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentRateLimiter {
    std::mutex mtx;
    RateLimiter rl;

    bool shouldAllow(const string& clientId, int timestamp) {
        std::lock_guard<std::mutex> lock(mtx);
        return rl.shouldAllow(clientId, timestamp);
    }
};
```

**Problem:** All clients contend on single lock.

### Level 2: Per-Client Locks (Sharded)

```cpp
class ShardedRateLimiter {
    static const int NUM_SHARDS = 256;
    array<std::mutex, NUM_SHARDS> mutexes;
    array<unordered_map<string, queue<int>>, NUM_SHARDS> shards;

    int getShard(const string& clientId) {
        return std::hash<string>{}(clientId) % NUM_SHARDS;
    }

    bool shouldAllow(const string& clientId, int timestamp) {
        int shard = getShard(clientId);
        std::lock_guard<std::mutex> lock(mutexes[shard]);
        return checkAndUpdate(shards[shard], clientId, timestamp);
    }
};
```

Clients in different shards don't contend.

### Level 3: Lock-Free Token Bucket

```cpp
class LockFreeTokenBucket {
    struct alignas(64) ClientBucket {  // Cache line aligned
        atomic<double> tokens;
        atomic<int64_t> lastRefillUs;
    };

    unordered_map<string, unique_ptr<ClientBucket>> buckets;
    std::shared_mutex mapMtx;  // Only for map access

    bool shouldAllow(const string& clientId, int64_t timestampUs) {
        ClientBucket* bucket;
        {
            std::shared_lock<std::shared_mutex> lock(mapMtx);
            bucket = buckets[clientId].get();
        }

        // Lock-free token update using CAS
        double tokens, newTokens;
        int64_t lastRefill, elapsed;

        do {
            tokens = bucket->tokens.load(memory_order_relaxed);
            lastRefill = bucket->lastRefillUs.load(memory_order_relaxed);
            elapsed = timestampUs - lastRefill;

            // Refill tokens based on elapsed time
            newTokens = min(maxTokens, tokens + elapsed * refillRate);
        } while (!bucket->tokens.compare_exchange_weak(
            tokens, newTokens - 1.0, memory_order_release));

        return newTokens >= 1.0;
    }
};
```

**Note:** CAS loop may retry under contention, but no blocking.

## Interview Discussion Points

**Q: "How to implement distributed rate limiting?"**

```
Option 1: Centralized (Redis)
- Single source of truth
- Lua script for atomic check-and-increment
- Latency: network round-trip per request

Option 2: Local + Sync
- Each server has local rate limiter
- Periodically sync counts across servers
- Slightly inaccurate but no per-request network call

Option 3: Consistent Hashing
- Route client to specific server
- That server handles all requests for that client
- No coordination needed, but uneven load
```

**Q: "How to handle clock skew in distributed systems?"**

```cpp
bool shouldAllow(const string& clientId, int64_t timestamp) {
    // Use server-local timestamp, not client-provided
    int64_t serverTime = getCurrentTimeMs();

    // Or use logical clocks (Lamport timestamps)
    // Or use NTP-synchronized clocks with bounded skew
}
```

**Q: "Token bucket vs sliding window vs fixed window?"**

| Algorithm | Burst Handling | Memory | Accuracy |
|-----------|---------------|--------|----------|
| Fixed Window | 2× burst at boundary | O(1) | Poor |
| Sliding Window Log | No burst | O(rate × window) | Exact |
| Sliding Window Counter | Slight burst | O(1) | ~99.5% |
| Token Bucket | Configurable burst | O(1) | Exact |
| Leaky Bucket | No burst (smoothed) | O(1) | Exact |

**Q: "How to implement rate limiting with quotas (daily/monthly limits)?"**

```cpp
class QuotaRateLimiter {
    struct ClientQuota {
        int dailyUsed;
        int monthlyUsed;
        int dailyLimit;
        int monthlyLimit;
        int lastDayReset;
        int lastMonthReset;
    };

    bool shouldAllow(const string& clientId, int timestamp) {
        ClientQuota& q = quotas[clientId];

        // Reset counters if period elapsed
        int currentDay = timestamp / 86400;
        if (currentDay > q.lastDayReset) {
            q.dailyUsed = 0;
            q.lastDayReset = currentDay;
        }

        // Check both rate limit AND quota
        if (q.dailyUsed >= q.dailyLimit) return false;
        if (q.monthlyUsed >= q.monthlyLimit) return false;

        q.dailyUsed++;
        q.monthlyUsed++;
        return checkRateLimit(clientId, timestamp);
    }
};
```
