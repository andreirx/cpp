# Logger Rate Limiter

**Difficulty:** Easy
**LeetCode:** 359
**Category:** Hash Table, Design, Sliding Window

## Problem Statement

Design a logger system that receives a stream of messages along with their timestamps. Each unique message should only be printed at most every 10 seconds (i.e., a message printed at timestamp `t` will prevent other identical messages from being printed until timestamp `t + 10`).

Implement the `Logger` class:
- `Logger()` Initializes the logger object.
- `bool shouldPrintMessage(int timestamp, string message)` Returns `true` if the message should be printed at the given timestamp, otherwise returns `false`.

## Constraints

- `0 <= timestamp <= 10^9`
- Every timestamp is passed in non-decreasing order.
- At most `10^4` calls to `shouldPrintMessage`.

## Examples

### Example 1
```
Input:
["Logger", "shouldPrintMessage", "shouldPrintMessage", "shouldPrintMessage",
 "shouldPrintMessage", "shouldPrintMessage", "shouldPrintMessage"]
[[], [1, "foo"], [2, "bar"], [3, "foo"], [8, "bar"], [10, "foo"], [11, "foo"]]

Output:
[null, true, true, false, false, false, true]

Explanation:
Logger logger = new Logger();
logger.shouldPrintMessage(1, "foo");  // true, next allowed at t=11
logger.shouldPrintMessage(2, "bar");  // true, next allowed at t=12
logger.shouldPrintMessage(3, "foo");  // false, t=3 < 11
logger.shouldPrintMessage(8, "bar");  // false, t=8 < 12
logger.shouldPrintMessage(10, "foo"); // false, t=10 < 11
logger.shouldPrintMessage(11, "foo"); // true, t=11 >= 11, next at t=21
```

## Key Interview Insight

This is a simple HashMap problem but becomes more interesting when discussing:
- Memory management (old messages cleanup)
- Concurrent access (thread safety)
- Distributed rate limiting (consistent hashing, token buckets)
