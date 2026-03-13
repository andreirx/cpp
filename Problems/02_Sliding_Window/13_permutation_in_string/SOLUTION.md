# Permutation in String - Solution

## The Core Insight

A permutation of s1 has the **exact same character frequencies** as s1. We need a window in s2 of size |s1| with matching frequencies.

## Approach 1: Fixed-Size Window with Frequency Comparison

### Why It Works

All permutations have the same length and same character counts. Slide a window of size |s1| over s2 and compare frequency maps.

### Algorithm Steps

```
1. If len(s1) > len(s2): return false
2. count1 = frequency map of s1
3. count2 = frequency map of first len(s1) chars of s2
4. If count1 == count2: return true
5. For i from len(s1) to len(s2)-1:
   a. Add s2[i] to count2
   b. Remove s2[i - len(s1)] from count2
   c. If count1 == count2: return true
6. Return false
```

### Walkthrough Example

```
s1 = "ab", s2 = "eidbaooo"

count1 = {a:1, b:1}

Initial window "ei": count2 = {e:1, i:1}
  count1 != count2

Slide to "id": add 'd', remove 'e'
  count2 = {i:1, d:1}
  count1 != count2

Slide to "db": add 'b', remove 'i'
  count2 = {d:1, b:1}
  count1 != count2

Slide to "ba": add 'a', remove 'd'
  count2 = {b:1, a:1}
  count1 == count2 → return true!
```

### Complexity
- Time: O(26 * (n - m)) for comparing maps each time
- Space: O(26) = O(1)

## Approach 2: Optimized with "matches" Counter

### Why It's Better

Instead of comparing 26 frequencies each slide, track how many character counts match. Only update affected characters.

### Algorithm Steps

```
1. count1[26], count2[26] for s1 and initial window
2. matches = count of i where count1[i] == count2[i]
3. For each slide:
   a. Add new char: adjust count2, update matches
   b. Remove old char: adjust count2, update matches
   c. If matches == 26: return true
4. Return false
```

### Updating Matches

```cpp
// Adding character c
if (count1[c] == count2[c]) matches--;      // Was matching, will change
count2[c]++;
if (count1[c] == count2[c]) matches++;      // Now matching?

// Removing character c
if (count1[c] == count2[c]) matches--;      // Was matching, will change
count2[c]--;
if (count1[c] == count2[c]) matches++;      // Now matching?
```

### Complexity
- Time: O(n) - constant work per slide
- Space: O(1)

## Approach 3: Using HashMap (For Variable Alphabet)

If not limited to lowercase letters:

```cpp
unordered_map<char, int> need, have;
for (char c : s1) need[c]++;

int left = 0, formed = 0;
for (int right = 0; right < s2.size(); right++) {
    char c = s2[right];
    have[c]++;
    if (have[c] == need[c]) formed++;

    // Shrink if window too large
    if (right - left + 1 > s1.size()) {
        char d = s2[left];
        if (have[d] == need[d]) formed--;
        have[d]--;
        left++;
    }

    if (formed == need.size()) return true;
}
return false;
```

## Why "matches == 26" Works

Each of 26 character positions must have equal counts:
- Characters in s1: count1[c] == count2[c] (same frequency)
- Characters not in s1: count1[c] == count2[c] == 0

When all 26 match, windows have identical composition.

## Edge Cases

1. **s1 longer than s2**: Impossible, return false early
2. **s1 equals s2**: Trivially true (s2 is a permutation of s1)
3. **s1 is subsequence but not substring**: "ac" in "abc" → false (gaps not allowed)
4. **Multiple valid positions**: Return true on first match

## Difference from Minimum Window Substring

| Aspect | Permutation in String | Minimum Window |
|--------|----------------------|----------------|
| Window size | Fixed (len(s1)) | Variable |
| Requirement | Exact match | At least required |
| Output | Boolean | Substring |

Permutation uses fixed window; Minimum Window uses variable.

## Common Mistake

Forgetting to handle characters with count 0:
- Both count1['z'] == 0 and count2['z'] == 0 means they "match"
- Initialize matches by counting ALL 26 positions, not just non-zero
