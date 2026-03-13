# Patterns to Recognize - Longest Repeating Character Replacement

## Pattern Category
**Variable Sliding Window** with frequency constraint

## Recognition Triggers

1. **"Longest substring"** - Variable sliding window for maximum
2. **"Change at most k"** - Constraint on modifications
3. **"Same letter"** - Frequency tracking needed

## The Key Insight

For any window to be valid:
```
(window_length) - (count of most frequent char) <= k
```

In other words: "characters we need to change" <= k

## Two Approaches

### Approach 1: Shrink When Invalid (Classic)
```cpp
int maxLen = 0, maxFreq = 0;
int count[26] = {};
int left = 0;

for (int right = 0; right < n; right++) {
    count[s[right] - 'A']++;
    maxFreq = max(maxFreq, count[s[right] - 'A']);

    // If window invalid, shrink from left
    while (right - left + 1 - maxFreq > k) {
        count[s[left] - 'A']--;
        left++;
    }

    maxLen = max(maxLen, right - left + 1);
}
```

### Approach 2: Never Shrink, Just Slide (Optimized)
```cpp
// Key insight: maxFreq never decreases in a useful way
// We only care about finding LONGER valid windows
// So we can keep window size when it becomes invalid

for (int right = 0; right < n; right++) {
    count[s[right] - 'A']++;
    maxFreq = max(maxFreq, count[s[right] - 'A']);

    if (right - left + 1 - maxFreq > k) {
        // Don't shrink window, just slide it
        count[s[left] - 'A']--;
        left++;
    }
}
return n - left;  // Final window size
```

## Why Not Update maxFreq When Shrinking?

This is the subtle optimization:
- We're looking for the LONGEST valid window
- maxFreq can only help us find longer windows
- If maxFreq decreases, we won't find anything longer
- So we can "lazily" keep maxFreq at its historical maximum

## Time & Space

| Approach | Time | Space |
|----------|------|-------|
| Shrink window | O(n) | O(26) |
| Slide window | O(n) | O(26) |

## Common Mistakes

1. **Recalculating maxFreq after shrinking**: Not necessary for correctness
2. **Using wrong formula**: It's `windowSize - maxFreq`, not `maxFreq - k`
3. **Off-by-one in window size**: `right - left + 1`

## Related Problems

- Longest Substring Without Repeating Characters
- Max Consecutive Ones III (binary version)
