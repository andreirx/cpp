# Valid Anagram - Solution

## The Core Insight

Anagrams have identical character frequencies. Two approaches: compare sorted strings, or compare character counts.

## Approach 1: Sorting

### Why It Works

Sorting normalizes both strings to the same canonical form if they're anagrams.

```
"anagram" → "aaagmnr"
"nagaram" → "aaagmnr"
Same → anagram
```

### Algorithm Steps

```
1. If lengths differ: return false
2. Sort both strings
3. Compare character by character
```

### Complexity
- Time: O(n log n)
- Space: O(1) if in-place sort, O(n) otherwise

## Approach 2: Character Counting (Optimal)

### Why It Works

Count characters in first string (increment), then verify against second string (decrement). If all counts return to zero, they're anagrams.

### Algorithm Steps

```
1. If lengths differ: return false
2. Create count array of size 26 (for lowercase)
3. For each character in s: count[c - 'a']++
4. For each character in t: count[c - 'a']--
5. If any count != 0: return false
6. Return true
```

### Walkthrough Example

```
s = "anagram", t = "nagaram"

After processing s: [3,0,0,0,0,0,1,0,0,0,0,0,1,1,0,0,0,1,0,0,0,0,0,0,0,0]
                     a         g     m n     r

After processing t: [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0]
                     All zeros → anagram!
```

### Complexity
- Time: O(n)
- Space: O(1) - fixed 26-element array

## Optimization: Single-Pass with Early Exit

Instead of two passes, use one array with one pass each:

```cpp
int count[26] = {0};
for (int i = 0; i < s.length(); i++) {
    count[s[i] - 'a']++;
    count[t[i] - 'a']--;
}
for (int i = 0; i < 26; i++) {
    if (count[i] != 0) return false;
}
return true;
```

Or with early termination during decrement:

```cpp
// First pass: count s
for (char c : s) count[c - 'a']++;

// Second pass: decrement with early exit
for (char c : t) {
    if (--count[c - 'a'] < 0) return false;  // More of c in t than s
}
return true;  // Length check ensures no excess in s
```

## Comparison

| Approach | Time | Space | Pros |
|----------|------|-------|------|
| Sort | O(n log n) | O(n) | Simple, works for any chars |
| Count Array | O(n) | O(1) | Optimal for fixed alphabet |
| HashMap Count | O(n) | O(k) | Works for Unicode |

## Follow-up: Unicode Characters

If strings contain Unicode (not just lowercase letters):

```cpp
std::unordered_map<char, int> count;
for (char c : s) count[c]++;
for (char c : t) {
    if (--count[c] < 0) return false;
}
return true;
```

Space becomes O(k) where k = unique characters.

## Edge Cases

1. **Empty strings**: "", "" → true (both have same zero characters)
2. **Different lengths**: "a", "ab" → false (quick reject)
3. **Same string**: "abc", "abc" → true
4. **Single character**: "a", "a" → true; "a", "b" → false

## Why Count Array Over HashMap?

For fixed alphabet (26 lowercase letters):
- Array: O(1) access, cache-friendly, no hashing overhead
- HashMap: O(1) average but with constant factor overhead

Array is strictly better when alphabet is small and known.
