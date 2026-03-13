# Longest Repeating Character Replacement - Solution

## The Core Insight

A window is valid if we can make all characters the same using ≤ k replacements. This means: `window_size - max_frequency ≤ k`. Maximize window size while maintaining validity.

## The Key Formula

```
characters_to_replace = window_size - count_of_most_frequent_char
```

If `characters_to_replace ≤ k`, window is valid (we can make it uniform).

## Approach: Sliding Window with Frequency Tracking

### Why It Works

Keep the most frequent character, replace everything else. If replacements needed exceed k, shrink window from left.

### Algorithm Steps

```
1. count[26] = frequency of each char in window
2. maxFreq = max frequency of any char in current window
3. left = 0, maxLen = 0
4. For right from 0 to n-1:
   a. count[s[right]]++
   b. maxFreq = max(maxFreq, count[s[right]])
   c. While (right - left + 1) - maxFreq > k:  // Invalid window
      - count[s[left]]--
      - left++
   d. maxLen = max(maxLen, right - left + 1)
5. Return maxLen
```

### Walkthrough Example

```
s = "AABABBA", k = 1

right=0, 'A': count={A:1}, maxFreq=1
  window_size=1, to_replace=1-1=0 ≤ 1 ✓ maxLen=1

right=1, 'A': count={A:2}, maxFreq=2
  window_size=2, to_replace=2-2=0 ≤ 1 ✓ maxLen=2

right=2, 'B': count={A:2,B:1}, maxFreq=2
  window_size=3, to_replace=3-2=1 ≤ 1 ✓ maxLen=3

right=3, 'A': count={A:3,B:1}, maxFreq=3
  window_size=4, to_replace=4-3=1 ≤ 1 ✓ maxLen=4

right=4, 'B': count={A:3,B:2}, maxFreq=3
  window_size=5, to_replace=5-3=2 > 1 ✗
  Shrink: remove 'A', count={A:2,B:2}, left=1
  window_size=4, to_replace=4-2=2 > 1 ✗
  Shrink: remove 'A', count={A:1,B:2}, left=2
  window_size=3, to_replace=3-2=1 ≤ 1 ✓ maxLen=4

right=5, 'B': count={A:1,B:3}, maxFreq=3
  window_size=4, to_replace=4-3=1 ≤ 1 ✓ maxLen=4

right=6, 'A': count={A:2,B:3}, maxFreq=3
  window_size=5, to_replace=5-3=2 > 1 ✗
  Shrink: remove 'B', count={A:2,B:2}, left=3
  window_size=4, to_replace=4-2=2 > 1 ✗
  Shrink: remove 'A', count={A:1,B:2}, left=4
  window_size=3, to_replace=3-2=1 ≤ 1 ✓ maxLen=4

Final: maxLen = 4
```

## Critical Insight: maxFreq Never Decreases (Optimization)

### Why We Don't Recalculate maxFreq After Shrinking

When we shrink, maxFreq might become stale (actual max could be lower). But this is **okay**:

1. We only care about finding a **longer** valid window
2. If maxFreq is stale (too high), window appears more valid than it is
3. This might prevent us from shrinking when we should...
4. But we only need a window **at least as long as current maxLen**
5. The maxLen will only update if we find a truly longer valid window

Essentially: using stale maxFreq is a **no-op** - it neither hurts correctness nor improves the answer.

### Strict Version (If Asked)

```cpp
// Recalculate true max after shrinking
while (window_size - maxFreq > k) {
    count[s[left]]--;
    left++;
    maxFreq = *max_element(count, count + 26);  // O(26) = O(1)
}
```

Same complexity but more "obviously correct."

## Complexity Analysis

**Time: O(n)**
- Each character processed once by right pointer
- Each character processed at most once by left pointer
- Total: O(2n) = O(n)

**Space: O(1)**
- Fixed-size count array (26 elements)

## Edge Cases

1. **k >= n**: Can replace everything, return n
2. **All same character**: return n (no replacements needed)
3. **k = 0**: Find longest run of identical characters
4. **Two characters**: Still works, just two counts matter

## Why Not Try Each Character as Target?

Could iterate: "What's the longest string of all A's? All B's? ..."

```cpp
// For each of 26 characters, find longest substring achievable
int maxLen = 0;
for (char target = 'A'; target <= 'Z'; target++) {
    maxLen = max(maxLen, longestWithTarget(s, k, target));
}
```

This is O(26n) = O(n), same complexity but 26x slower in practice. The single-pass approach implicitly considers all characters.
