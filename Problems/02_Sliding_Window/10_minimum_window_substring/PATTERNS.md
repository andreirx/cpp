# Patterns to Recognize - Minimum Window Substring

## Pattern Category
**Constraint-based Sliding Window** - expand until valid, shrink while valid

## Recognition Triggers

1. **"Minimum window/substring"** - Sliding window looking for smallest valid
2. **"Contains all characters"** - Need frequency tracking
3. **"Including duplicates"** - HashMap for counts, not just set

## The Template

```cpp
// Setup: count what we need
unordered_map<char, int> need;  // chars needed and their counts
for (char c : t) need[c]++;
int required = need.size();  // distinct chars to satisfy

// Window state
unordered_map<char, int> window;  // current window counts
int formed = 0;  // how many chars fully satisfied

int left = 0;
int minLen = INT_MAX, minLeft = 0;

for (int right = 0; right < s.length(); right++) {
    // Expand: add s[right] to window
    char c = s[right];
    window[c]++;
    if (need.count(c) && window[c] == need[c]) {
        formed++;
    }

    // Contract: shrink while valid
    while (formed == required) {
        // Update answer
        if (right - left + 1 < minLen) {
            minLen = right - left + 1;
            minLeft = left;
        }

        // Remove s[left] from window
        char d = s[left];
        if (need.count(d) && window[d] == need[d]) {
            formed--;
        }
        window[d]--;
        left++;
    }
}

return minLen == INT_MAX ? "" : s.substr(minLeft, minLen);
```

## Why O(m + n)?

- Building `need` map: O(n)
- Main loop: `right` goes 0 to m-1 = O(m)
- Inner while: `left` only moves forward, total O(m) across all iterations
- Each character added/removed from window once: O(m)
- Total: O(m + n)

## The `formed` vs `required` Trick

Instead of checking all frequencies every time:
- `required` = number of distinct chars in t
- `formed` = number of chars where `window[c] >= need[c]`
- Window is valid when `formed == required`

This makes validity check O(1) instead of O(|t|).

## Common Mistakes

1. **Checking `window[c] >= need[c]` vs `==`**: Use `==` for incrementing formed
2. **Decrementing formed before or after window update**: Consistency matters
3. **Not handling chars in s but not in t**: They don't affect `formed`
4. **Off-by-one in substring extraction**: `s.substr(start, length)`

## Related Problems

- Longest Substring Without Repeating Characters
- Permutation in String
- Find All Anagrams in String
- Substring with Concatenation of All Words

## Optimization: Two Arrays Instead of Maps

If only uppercase/lowercase letters:
```cpp
int need[128] = {};
int window[128] = {};
```
Faster due to no hashing overhead.
