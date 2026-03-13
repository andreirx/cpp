# Patterns to Recognize - Valid Anagram

## Pattern Category
**Character Frequency Comparison**

## Recognition Triggers

1. **"Anagram"** - Same characters, same counts
2. **"Rearranging letters"** - Order doesn't matter, frequency does
3. **"Same letters"** - Character counting problem

## Approaches

### Approach 1: Sort and Compare
```cpp
sort(s); sort(t);
return s == t;
```
Time: O(n log n), Space: O(1) if in-place allowed

### Approach 2: Count Array (fixed alphabet)
```cpp
int count[26] = {};
for each char in s: count[c-'a']++;
for each char in t: count[c-'a']--;
return all counts == 0;
```
Time: O(n), Space: O(1)

### Approach 3: Single Pass Count
```cpp
int count[26] = {};
for (int i = 0; i < n; i++) {
    count[s[i]-'a']++;
    count[t[i]-'a']--;
}
```
Time: O(n), Space: O(1)

## Quick Length Check

```cpp
if (s.length() != t.length()) return false;
```
**Always do this first!** - O(1) early exit for obvious non-anagrams.

## Unicode Follow-up

For Unicode characters:
- Can't use fixed array (too many possible characters)
- Use `unordered_map<char32_t, int>` or `unordered_map<wchar_t, int>`
- Same logic: count up for s, count down for t, check all zeros

```cpp
std::unordered_map<char32_t, int> counts;
for (char32_t c : s) counts[c]++;
for (char32_t c : t) {
    if (--counts[c] < 0) return false;
}
return true;
```

## Common Mistakes

1. **Forgetting length check**: Different lengths can never be anagrams
2. **Not handling case sensitivity**: Problem says lowercase, but clarify
3. **Off-by-one in array**: 'a'-'a'=0, 'z'-'a'=25, array needs 26 slots

## Related Problems

- Group Anagrams
- Find All Anagrams in a String
- Permutation in String
