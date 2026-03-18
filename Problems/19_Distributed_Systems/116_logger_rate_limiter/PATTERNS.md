# Patterns to Recognize - Logger Rate Limiter

## Pattern Category
**Time-Based Deduplication** - Suppress duplicates within time window.

## Recognition Triggers

1. **"At most once per N seconds"** - Time-based rate limiting
2. **"Suppress duplicates"** - Deduplication within window
3. **"Print/allow only if enough time passed"** - Cooldown period
4. **"Rate limiter"** - Classic system design component

## Mental Model

```
HashMap: message → last_printed_timestamp

shouldPrint(timestamp, message):
    if message not in map:
        map[message] = timestamp
        return true
    if timestamp - map[message] >= 10:
        map[message] = timestamp
        return true
    return false
```

## Approaches

| Approach | Time | Space | Memory Cleanup |
|----------|------|-------|----------------|
| HashMap | O(1) | O(n) | None (grows forever) |
| HashMap + Queue | O(1) amortized | O(window) | Old entries removed |
| LRU Cache | O(1) | O(capacity) | Oldest evicted |

## Memory Cleanup (Important for Production)

Basic HashMap grows unbounded. Solutions:

1. **Queue-based cleanup**: Store (timestamp, message) in queue, remove expired
2. **Lazy cleanup**: Remove expired on next access to same key
3. **Periodic cleanup**: Background thread removes old entries
4. **LRU eviction**: Limit size, evict oldest

## Common Mistakes

1. **Forgetting edge case**: First occurrence always allowed
2. **Off-by-one**: ">= 10" vs "> 10" (depends on problem)
3. **Memory leak**: Not cleaning up old messages

## C++11 Specific Notes

```cpp
#include <unordered_map>
#include <string>

class Logger {
    std::unordered_map<std::string, int> lastPrinted;

public:
    bool shouldPrintMessage(int timestamp, const std::string& message) {
        auto it = lastPrinted.find(message);
        if (it == lastPrinted.end() || timestamp - it->second >= 10) {
            lastPrinted[message] = timestamp;
            return true;
        }
        return false;
    }
};
```

## Thread-Safe Version

```cpp
class ThreadSafeLogger {
    std::unordered_map<std::string, int> lastPrinted;
    std::mutex mtx;

public:
    bool shouldPrintMessage(int timestamp, const std::string& message) {
        std::lock_guard<std::mutex> lock(mtx);
        // Same logic...
    }
};
```

## Related Problems

- Design Hit Counter (LC 362)
- Design Bounded Blocking Queue (LC 1188)
- Rate Limiter (custom)
