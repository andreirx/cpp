# Patterns to Recognize - Permutation in String

## Pattern Category
**Fixed-Size Sliding Window** with frequency matching

## Recognition Triggers

1. **"Permutation"** - Same characters, any order = frequency match
2. **"Substring of s2"** - Contiguous = sliding window
3. **"Contains"** - Boolean result, any valid window

## The Approach

```
Window size = len(s1)
For each window in s2:
    If window frequencies == s1 frequencies:
        return true
return false
```

## Frequency Comparison Methods

### Method 1: Compare Arrays
```cpp
bool matches(int* a, int* b) {
    for (int i = 0; i < 26; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}
```
O(26) = O(1) per comparison, O(26 * n) total

### Method 2: Count Matches
Track how many characters have matching frequency:
```cpp
int matches = 0;  // How many chars have window[c] == need[c]

// When we add a character c:
if (window[c] == need[c]) matches++;
else if (window[c] == need[c] + 1) matches--;  // Was matching, now doesn't

// When we remove a character c:
if (window[c] == need[c]) matches++;  // Now matches
else if (window[c] == need[c] - 1) matches--;  // Was matching, now doesn't

// Valid when matches == 26
```
O(1) per step, O(n) total

## Why Fixed Window Works

- Permutation must have same length as s1
- So window size is fixed at `len(s1)`
- Just slide and check frequencies

## Time & Space

| Method | Time | Space |
|--------|------|-------|
| Compare arrays | O(26 * n) | O(26) |
| Count matches | O(n) | O(26) |

## Related Problems

- Find All Anagrams in String (return all positions)
- Minimum Window Substring (variable window)
- Valid Anagram

## Common Mistakes

1. **Checking characters not in s1**: They should have count 0 in window
2. **Off-by-one in window**: `i >= len(s1)` before removing old char
3. **Not handling s1 longer than s2**: Return false immediately
