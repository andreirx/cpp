# Non-Overlapping Intervals - Solution

## The Core Insight

This is the **interval scheduling maximization** problem. Greedily keep intervals with the **earliest end time** - they leave the most room for subsequent intervals.

## Approach: Greedy by End Time

### Why Sort by End?

An interval with earlier end time is "safer" - it blocks fewer future options.

```
[1,10] vs [1,2]
Keeping [1,2] allows [3,4], [5,6], ...
Keeping [1,10] blocks all those
```

### Algorithm Steps

```
1. Sort intervals by end time
2. end = -infinity, count = 0
3. For each interval [start, finish]:
   a. If start >= end:  // No overlap
      end = finish      // Keep this interval
   b. Else:
      count++           // Remove this interval
4. Return count
```

### Walkthrough Example

```
intervals = [[1,2], [2,3], [3,4], [1,3]]

After sort by end: [[1,2], [2,3], [1,3], [3,4]]

end = -∞
[1,2]: 1 >= -∞ → keep, end = 2
[2,3]: 2 >= 2 → keep, end = 3
[1,3]: 1 < 3 → overlap, remove, count = 1
[3,4]: 3 >= 3 → keep, end = 4

Remove 1 interval
```

## Alternative: Count to Keep

```
minRemovals = totalIntervals - maxNonOverlapping
```

Sort by end, count how many we can keep (greedy):

```cpp
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    sort(intervals.begin(), intervals.end(),
         [](auto& a, auto& b) { return a[1] < b[1]; });

    int kept = 1;
    int end = intervals[0][1];

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] >= end) {
            kept++;
            end = intervals[i][1];
        }
    }

    return intervals.size() - kept;
}
```

## Complexity Analysis

**Time: O(n log n)** for sorting

**Space: O(1)** excluding sort

## Why Greedy Works

### What is an Exchange Argument?

An exchange argument is a standard proof technique for greedy algorithms. The structure:

1. **Assume** an optimal solution O exists that differs from the greedy solution G
2. **Identify** a specific point of difference: a choice in O that differs from G
3. **Exchange** that choice with the greedy choice, and show the solution does not
   get worse
4. **Repeat** until O is transformed into G
5. **Conclude** G is at least as good as O, therefore G is optimal

The name comes from step 3: you "exchange" one element at a time. This is one of
two standard greedy correctness proofs (the other is "greedy stays ahead," which
shows the greedy solution is at least as good as any alternative after each step).

### The Exchange Argument for This Problem

**Claim:** Sorting by end time and greedily keeping non-overlapping intervals
maximizes the number of intervals kept.

**Proof:**

Let G = greedy solution, O = any optimal solution. Both select non-overlapping
subsets. Suppose G and O first differ at position i: G keeps interval g_i, O keeps
interval o_i.

Since G sorts by end time and selects greedily, g_i has the earliest end time among
all intervals compatible with the previous selections. Therefore:

```
g_i.end ≤ o_i.end
```

Now replace o_i with g_i in O. This is valid because:
- g_i is compatible with everything before position i (same selections up to i)
- g_i.end ≤ o_i.end, so any interval after o_i that was compatible with o_i is
  also compatible with g_i (g_i leaves MORE room, not less)

The modified O has the same size and is still valid. Repeat for every point of
difference. After all exchanges, O = G. Since O was optimal and we never reduced
its size, G is also optimal.

## Edge Cases

1. **No intervals**: Return 0
2. **No overlaps**: Return 0
3. **All same interval**: Remove n-1
4. **Nested intervals**: Keep outermost or innermost?
   - Sort by end keeps innermost (ends earliest)

## Comparison: Sort by Start vs End

**Sort by end (correct):**
```
[[1,3], [2,4]] → keep [1,3], remove [2,4]
```

**Sort by start (wrong for this problem):**
```
[[1,3], [2,4]] → keep [1,3], but we could keep [2,4] too... wait, they overlap.
```

Sorting by end gives optimal non-overlapping selection.

## Visual

```
Sort by end:
|--|        [1,2] ← keep (ends earliest)
  |--|      [2,3] ← keep
|---|       [1,3] ← skip (overlaps)
    |--|    [3,4] ← keep

Keep: 3, Remove: 1
```
