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

When we shrink the window, the true maximum frequency might drop below
`maxFreq`. But we never update `maxFreq` downward. This is correct because
a stale `maxFreq` can never cause a wrong answer. Here is the formal
argument.

**What stale maxFreq does:** A stale (too high) maxFreq makes the validity
condition `window_size - maxFreq <= k` EASIER to satisfy. The window appears
valid when it might not be. This prevents the window from shrinking below
`maxFreq + k` — it effectively maintains a minimum window size equal to the
best valid window found so far.

**Why maxLen never records a wrong answer:** Suppose the current best is
`maxLen = M`, achieved when maxFreq was truly `F` (so `M = F + k`). After
that, maxFreq stays at F even when the true max drops. The window slides at
size M without shrinking. Every `maxLen = max(maxLen, right - left + 1)`
update sees `right - left + 1 <= M` because:

- Growing past M requires `(M+1) - maxFreq <= k`, i.e., `(M+1) - F <= k`.
  Since `M = F + k`, this gives `F + k + 1 - F = k + 1 <= k`, which is
  FALSE. The window cannot grow past M with a stale maxFreq.

- Growing past M requires maxFreq to INCREASE. The only way maxFreq
  increases is via `maxFreq = max(maxFreq, count[s[right]])` — a fresh,
  correct update from the current window's right expansion. At that moment,
  `count[s[right]]` is the true frequency of that character in the window,
  so the new maxFreq is genuine.

**Summary:** maxLen only increases when maxFreq is freshly updated to a
new correct value. Between updates, the window slides at its current best
size, unable to grow or shrink. Stale maxFreq acts as a floor that says
"don't bother with windows smaller than the best we've already found."

**Concrete example:**

```
s = "AABABBA", k = 1

After right=3: maxFreq=3 (three A's), window="AABA", maxLen=4
  Window can't grow past 4 unless some char reaches freq > 3.

right=4 'B': count[B]=2, maxFreq stays 3
  Window size 5: 5-3=2 > 1 → shrink to 4. Window slides.

right=5 'B': count[B]=3, maxFreq = max(3,3) = 3
  Window size 4: 4-3=1 ≤ 1 → valid. Still maxLen=4.

right=6 'A': count[A]=2, maxFreq stays 3
  Window would be size 5: 5-3=2 > 1 → shrink to 4. No improvement.

If we HAD recalculated maxFreq, we'd get maxFreq=2, window shrinks to 3.
Then grows again to 3. Same final answer: 4.
```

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
