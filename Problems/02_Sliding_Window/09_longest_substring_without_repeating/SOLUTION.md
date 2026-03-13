# Longest Substring Without Repeating Characters - Solution

## The Core Insight

A valid window has no repeating characters. When we find a repeat, we must shrink from the left until uniqueness is restored. This is the **variable-size sliding window** pattern.

## Approach: Sliding Window with HashSet/HashMap

### Why It Works

Maintain a window [left, right] where all characters are unique.
- Expand right: try to add new character
- If duplicate found: shrink left until duplicate is removed
- Track maximum window size seen

### Algorithm Steps (HashSet)

```
1. left = 0, maxLen = 0
2. seen = empty set
3. For right from 0 to n-1:
   a. While s[right] in seen:
      - Remove s[left] from seen
      - left++
   b. Add s[right] to seen
   c. maxLen = max(maxLen, right - left + 1)
4. Return maxLen
```

### Walkthrough Example

```
s = "abcabcbb"

right=0, 'a': seen={}, 'a' not in seen → seen={a}, maxLen=1
right=1, 'b': seen={a}, 'b' not in seen → seen={a,b}, maxLen=2
right=2, 'c': seen={a,b}, 'c' not in seen → seen={a,b,c}, maxLen=3
right=3, 'a': seen={a,b,c}, 'a' IN seen
  → remove s[0]='a', left=1, seen={b,c}
  → 'a' not in seen now → seen={a,b,c}, maxLen=3
right=4, 'b': seen={a,b,c}, 'b' IN seen
  → remove s[1]='b', left=2, seen={a,c}
  → 'b' not in seen now → seen={a,b,c}, maxLen=3
right=5, 'c': seen={a,b,c}, 'c' IN seen
  → remove s[2]='c', left=3, seen={a,b}
  → 'c' not in seen now → seen={a,b,c}, maxLen=3
right=6, 'b': seen={a,b,c}, 'b' IN seen
  → remove s[3]='a', left=4, seen={b,c}
  → 'b' still in seen
  → remove s[4]='b', left=5, seen={c}
  → 'b' not in seen now → seen={b,c}, maxLen=3
right=7, 'b': seen={b,c}, 'b' IN seen
  → remove s[5]='c', left=6, seen={b}
  → 'b' still in seen
  → remove s[6]='b', left=7, seen={}
  → 'b' not in seen now → seen={b}, maxLen=3

Final: maxLen = 3
```

## Optimized Approach: HashMap with Direct Jump

### Why It's Better

Instead of removing characters one by one, **jump left pointer directly** to one past the last occurrence of the duplicate.

### Algorithm Steps (HashMap)

```
1. left = 0, maxLen = 0
2. lastSeen = map: character → last index
3. For right from 0 to n-1:
   a. If s[right] in lastSeen AND lastSeen[s[right]] >= left:
      - left = lastSeen[s[right]] + 1
   b. lastSeen[s[right]] = right
   c. maxLen = max(maxLen, right - left + 1)
4. Return maxLen
```

### Critical Detail: `>= left` Check

```
lastSeen[s[right]] >= left
```

This ensures we only consider duplicates **within the current window**. Characters outside (before left) are irrelevant.

### Walkthrough with HashMap

```
s = "abba"

right=0, 'a': lastSeen={}, left=0 → lastSeen={a:0}, maxLen=1
right=1, 'b': lastSeen={a:0}, left=0 → lastSeen={a:0,b:1}, maxLen=2
right=2, 'b': lastSeen={a:0,b:1}, lastSeen['b']=1 >= left=0
  → left = 1+1 = 2, lastSeen={a:0,b:2}, maxLen=2
right=3, 'a': lastSeen={a:0,b:2}, lastSeen['a']=0 < left=2
  → 'a' outside window, ignore duplicate! → lastSeen={a:3,b:2}, maxLen=2

Final: maxLen = 2 (substrings "ab" or "ba")
```

## Complexity Analysis

**HashSet Approach:**
- Time: O(2n) = O(n) - each character added and removed at most once
- Space: O(min(n, alphabet_size))

**HashMap Approach:**
- Time: O(n) - single pass, no inner while loop
- Space: O(min(n, alphabet_size))

## Edge Cases

1. **Empty string**: "" → 0
2. **All same**: "aaaa" → 1
3. **All different**: "abcd" → 4
4. **Single char**: "a" → 1

## C++ Implementation Note

For ASCII characters, can use array instead of HashMap:

```cpp
int lastSeen[128];
memset(lastSeen, -1, sizeof(lastSeen));
// lastSeen[s[right]] gives last index, -1 if never seen
```

## Why Sliding Window?

The problem has **optimal substructure**: if we have a valid window, extending it might keep it valid or break it. The monotonic movement of left pointer (never moves backward) gives O(n) complexity.
