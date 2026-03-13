# Group Anagrams - Solution

## The Core Insight

Anagrams have the **same character frequency**. We need a canonical representation that's identical for all anagrams of the same word. Two options: sorted string or character count.

## Approach 1: Sorted String as Key

### Why It Works

Sorting rearranges characters into a canonical order. All anagrams produce the same sorted string.
- "eat" → "aet"
- "tea" → "aet"
- "ate" → "aet"

### Algorithm Steps

```
1. Create map: sorted_string → list of original strings
2. For each word in input:
   a. Sort the word to get key
   b. Append original word to map[key]
3. Return all values from map
```

### Walkthrough Example

```
Input: ["eat", "tea", "tan", "ate", "nat", "bat"]

"eat" → sort → "aet" → map["aet"] = ["eat"]
"tea" → sort → "aet" → map["aet"] = ["eat", "tea"]
"tan" → sort → "ant" → map["ant"] = ["tan"]
"ate" → sort → "aet" → map["aet"] = ["eat", "tea", "ate"]
"nat" → sort → "ant" → map["ant"] = ["tan", "nat"]
"bat" → sort → "abt" → map["abt"] = ["bat"]

Output: [["eat","tea","ate"], ["tan","nat"], ["bat"]]
```

## Approach 2: Character Count as Key

### Why It Works

Instead of sorting, count character frequencies. Encode as a string like "a2b1c0..." or use the counts directly.

```
"eat" → [1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0]
         a       e                             t
```

### Algorithm Steps

```
1. Create map: frequency_key → list of strings
2. For each word:
   a. Count characters (26-element array)
   b. Convert to string key: "1#0#0#0#1#...#1#..."
   c. Append word to map[key]
3. Return all values
```

## Complexity Analysis

### Approach 1: Sorted Key

**Time: O(n · k log k)**
- n = number of strings
- k = max string length
- Sorting each string: O(k log k)

**Space: O(n · k)**
- Storing all strings in map

### Approach 2: Count Key

**Time: O(n · k)**
- Counting each string: O(k)
- Creating key: O(26) = O(1)

**Space: O(n · k)**
- Same storage needs

## Which Approach to Choose?

| Factor | Sorted | Count |
|--------|--------|-------|
| Time | O(n·k log k) | O(n·k) |
| Code simplicity | Simpler | More code |
| Key size | k characters | 26 counts |
| Unicode support | Yes | Needs expansion |

**Interview recommendation**: Start with sorted (simpler), mention count as optimization for long strings.

## C++ Implementation Notes

### Sorted Key
```cpp
std::string key = s;
std::sort(key.begin(), key.end());
groups[key].push_back(s);
```

### Count Key
```cpp
std::string key(26, '0');
for (char c : s) key[c - 'a']++;
groups[key].push_back(s);
```

The count key avoids sorting but creates fixed-size keys.

## Edge Cases

1. **Empty strings**: ["", "", "a"] → [["", ""], ["a"]] - empty strings are anagrams of each other
2. **Single characters**: ["a", "b", "a"] → [["a", "a"], ["b"]]
3. **All same**: ["ab", "ba", "ab"] → [["ab", "ba", "ab"]]
4. **All different**: ["a", "b", "c"] → [["a"], ["b"], ["c"]]

## Why HashMap is Essential

Without HashMap, grouping requires:
- Comparing every pair: O(n² · k)
- Or sorting all strings then grouping adjacent: O(n · k log k + n log n)

HashMap provides O(1) group lookup, making it O(n · k log k) or O(n · k).
