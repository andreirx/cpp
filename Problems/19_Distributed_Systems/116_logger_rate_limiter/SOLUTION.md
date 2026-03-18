# Logger Rate Limiter - Solution

## The Core Insight

Track last printed timestamp for each message. Allow print only if sufficient time has passed.

## Approach: HashMap

```cpp
class Logger {
    unordered_map<string, int> lastPrinted;

public:
    bool shouldPrintMessage(int timestamp, string message) {
        auto it = lastPrinted.find(message);

        // First occurrence or cooldown expired
        if (it == lastPrinted.end() || timestamp - it->second >= 10) {
            lastPrinted[message] = timestamp;
            return true;
        }

        return false;
    }
};
```

## Complexity

**Time:** O(1) per call (HashMap operations)
**Space:** O(n) where n = unique messages (grows unbounded)

## Memory Cleanup Problem

The basic solution has memory leak: old messages stay forever.

### Solution 1: Queue-based Cleanup

```cpp
class Logger {
    unordered_map<string, int> lastPrinted;
    queue<pair<int, string>> history;

public:
    bool shouldPrintMessage(int timestamp, string message) {
        // Cleanup expired entries
        while (!history.empty() && timestamp - history.front().first >= 10) {
            auto& old = history.front();
            if (lastPrinted[old.second] == old.first) {
                lastPrinted.erase(old.second);
            }
            history.pop();
        }

        if (lastPrinted.count(message) == 0 ||
            timestamp - lastPrinted[message] >= 10) {
            lastPrinted[message] = timestamp;
            history.push({timestamp, message});
            return true;
        }
        return false;
    }
};
```

### Solution 2: LRU Cache

Use an LRU cache with limited capacity. Old entries naturally evicted.

## Walkthrough

```
shouldPrint(1, "foo"):
  "foo" not in map → add (foo → 1) → return true

shouldPrint(2, "bar"):
  "bar" not in map → add (bar → 2) → return true

shouldPrint(3, "foo"):
  "foo" in map at 1, 3 - 1 = 2 < 10 → return false

shouldPrint(8, "bar"):
  "bar" in map at 2, 8 - 2 = 6 < 10 → return false

shouldPrint(10, "foo"):
  "foo" in map at 1, 10 - 1 = 9 < 10 → return false

shouldPrint(11, "foo"):
  "foo" in map at 1, 11 - 1 = 10 >= 10 → update (foo → 11) → return true
```

## Edge Cases

1. **Same message, same timestamp**: Second call returns false
2. **Exactly 10 seconds apart**: Returns true (>= 10)
3. **Different messages**: Independent rate limiting

## Production Considerations

1. **Thread safety**: Add mutex for concurrent access
2. **Memory bound**: Use LRU or periodic cleanup
3. **Persistence**: Store state in Redis for distributed systems
4. **Monitoring**: Track rate limit hits for debugging
