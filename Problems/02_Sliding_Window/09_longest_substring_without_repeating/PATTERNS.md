# Patterns to Recognize - Longest Substring Without Repeating

## Pattern Category
**Variable-Length Sliding Window** with uniqueness constraint

## Recognition Triggers

1. **"Substring"** - Contiguous elements, sliding window candidate
2. **"Without repeating"** - Need to track what's in window
3. **"Longest"** - Track maximum during window expansion

## Sliding Window Template

```cpp
int left = 0, maxLen = 0;
unordered_map<char, int> lastSeen;

for (int right = 0; right < n; right++) {
    char c = s[right];

    // If char was seen and is within current window, shrink window
    if (lastSeen.count(c) && lastSeen[c] >= left) {
        left = lastSeen[c] + 1;  // Jump past the duplicate
    }

    lastSeen[c] = right;
    maxLen = max(maxLen, right - left + 1);
}
```

## The Key Insight

When we find a duplicate at position `right`:
- We know its previous position from the map
- We can jump `left` directly to `previous_position + 1`
- No need to increment `left` one at a time

## Why This is O(n)

- Each character is added to the map once: O(n) adds
- `right` moves from 0 to n-1: n iterations
- `left` only moves forward, never backward
- Total work: O(n)

## Variants

### Using Set (simpler, but O(n) worst case per char)
```cpp
unordered_set<char> window;
while (window.count(s[right])) {
    window.erase(s[left++]);  // Shrink one at a time
}
window.insert(s[right]);
```
Still O(n) overall but more work.

### Using Array (faster for ASCII)
```cpp
int lastSeen[128];
memset(lastSeen, -1, sizeof(lastSeen));
```

## Common Mistakes

1. **Not checking if previous occurrence is in current window**:
   `lastSeen[c] >= left` is crucial
2. **Off-by-one on window size**: `right - left + 1`
3. **Not updating lastSeen after duplicate**: Always update position

## Related Problems

- Minimum Window Substring (harder)
- Longest Repeating Character Replacement
- Permutation in String
- Find All Anagrams in String

## Time & Space

| Approach | Time | Space |
|----------|------|-------|
| Brute Force | O(n³) | O(min(n, charset)) |
| Sliding Window + Map | O(n) | O(min(n, charset)) |
| Sliding Window + Array | O(n) | O(charset) |
