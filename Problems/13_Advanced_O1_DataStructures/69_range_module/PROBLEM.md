# Range Module (Dynamic Interval Management)

## Problem Statement

Design a data structure to track ranges (half-open intervals `[left, right)`).

Implement the `RangeModule` class:

- `void addRange(int left, int right)` - Add the interval `[left, right)`, merging with overlapping intervals
- `boolean queryRange(int left, int right)` - Return true if every number in `[left, right)` is being tracked
- `void removeRange(int left, int right)` - Remove tracking for numbers in `[left, right)`

---

## Constraints

- `1 <= left < right <= 10^9`
- At most `10^4` calls to `addRange`, `queryRange`, and `removeRange`

---

## Examples

### Example 1
```
RangeModule rm = new RangeModule();
rm.addRange(10, 20);      // Track [10, 20)
rm.removeRange(14, 16);   // Stop tracking [14, 16)
                          // Now tracking: [10, 14), [16, 20)
rm.queryRange(10, 14);    // true (fully covered)
rm.queryRange(13, 15);    // false (14 is not tracked)
rm.queryRange(16, 17);    // true
```

---

## Key Insights

1. **Use std::map<int, int>**: Maps `start → end` for each interval
2. **Maintain invariant**: No two intervals overlap or touch
3. **Merge on add**: Adjacent/overlapping intervals become one
4. **Split on remove**: One interval might become two

---

## Real-World Analogy

**Memory Management Unit (MMU)** tracking allocated memory pages:
- `addRange`: Allocate contiguous pages
- `removeRange`: Free pages (might create holes)
- `queryRange`: Check if pages are all allocated

Also applies to:
- Calendar free/busy time tracking
- Video buffering (which segments are cached)
- Database range locking
