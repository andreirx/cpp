# Minimum Window Substring - Solution

## The Core Insight

Find the smallest window in `s` containing all characters of `t`. Expand right to include characters, shrink left to minimize. Track when window is "complete" (contains all required characters).

## Approach: Sliding Window with Two Frequency Maps

### Why It Works

1. Know what we need: frequency map of `t`
2. Track what we have: frequency map of current window
3. "Formed" counter: tracks how many distinct characters have met their required count

### Algorithm Steps

```
1. Create need = frequency map of t
2. have = 0 (distinct chars with sufficient count)
3. left = 0, minLen = infinity, minStart = 0
4. For right from 0 to len(s)-1:
   a. Add s[right] to window counts
   b. If window_count[s[right]] == need[s[right]]:
      - have++ (this char now satisfied)
   c. While have == distinct_chars_in_t (window valid):
      - If (right - left + 1) < minLen:
        * Update minLen and minStart
      - Remove s[left] from window counts
      - If window_count[s[left]] < need[s[left]]:
        * have-- (this char no longer satisfied)
      - left++
5. Return minLen == infinity ? "" : s.substr(minStart, minLen)
```

### Walkthrough Example

```
s = "ADOBECODEBANC", t = "ABC"

need = {A:1, B:1, C:1}, distinct = 3

right=0, 'A': window={A:1}, have=1 (A satisfied)
right=1, 'D': window={A:1,D:1}, have=1
right=2, 'O': window={A:1,D:1,O:1}, have=1
right=3, 'B': window={A:1,D:1,O:1,B:1}, have=2 (B satisfied)
right=4, 'E': window={...E:1}, have=2
right=5, 'C': window={...C:1}, have=3 (C satisfied) ← VALID!
  Window valid, size=6, minLen=6, minStart=0 "ADOBEC"
  Shrink: remove 'A', window={A:0,...}, have=2 ← no longer valid, left=1

right=6, 'O': have=2
right=7, 'D': have=2
right=8, 'E': have=2
right=9, 'B': window={B:2}, have=2 (already satisfied)
right=10, 'A': window={A:1}, have=3 ← VALID!
  Window "DOBECODEBA" size=10 > minLen, don't update
  Shrink: remove 'D', still valid
  Shrink: remove 'O', still valid
  ...
  Shrink: remove 'B', window={B:1}, still have=3
  Shrink: remove 'E', still valid
  Window "CODEBA" size=6 == minLen, don't update (same)
  Shrink: remove 'C', have=2 ← invalid, left=6

right=11, 'N': have=2
right=12, 'C': window={C:1}, have=3 ← VALID!
  Window "EBANC" size=5 < minLen, update! minLen=5, minStart=8
  Shrink: remove 'E', still valid
  Window "BANC" size=4 < minLen, update! minLen=4, minStart=9
  Shrink: remove 'B', have=2 ← invalid

Final: "BANC"
```

## Complexity Analysis

**Time: O(|s| + |t|)**
- Building need map: O(|t|)
- Each character in s added once, removed once: O(2|s|) = O(|s|)

**Space: O(|s| + |t|)**
- Two frequency maps, each at most O(unique characters)

## Why "have" Counter Works

Instead of comparing entire frequency maps each time (O(alphabet_size)), we track:
- Increment `have` when a character's count **first reaches** required count
- Decrement `have` when a character's count **drops below** required count

This gives O(1) validity check.

## Edge Cases

1. **t longer than s**: Return ""
2. **t not in s**: Return ""
3. **t equals s**: Return s
4. **t has duplicates**: "AA" needs 2 A's, not just presence

## Implementation Detail: When to Update `have`

```cpp
// After adding character
if (need.count(c) && window[c] == need[c]) {
    have++;  // Exactly met, not exceeded
}

// Before removing character
if (need.count(c) && window[c] == need[c]) {
    have--;  // About to drop below
}
window[c]--;
```

The comparison is `==` not `>=` because:
- We only increment when first meeting the requirement
- We only decrement when dropping below requirement

## Common Mistakes

1. **Forgetting duplicates in t**: Must track counts, not just presence
2. **Updating have incorrectly**: Must be exactly when crossing the threshold
3. **Not handling characters not in t**: Check `need.count(c)` before comparing
