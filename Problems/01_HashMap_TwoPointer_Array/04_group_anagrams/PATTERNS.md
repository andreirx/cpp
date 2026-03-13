# Patterns to Recognize - Group Anagrams

## Pattern Category
**Canonical Form Hashing** - Transform elements to a canonical form, use as hash key

## Recognition Triggers

1. **"Group by some equivalence"** - Hash map with computed key
2. **"Anagrams"** - Same characters, different order
3. **"Clustering/grouping"** - Map from key → list of values

## Mental Model

```
For each string:
    key = canonical_form(string)   // sorted or char count
    map[key].push_back(string)

Return all map values
```

## Canonical Form Options

### Option 1: Sorted String
```cpp
std::string key = str;
std::sort(key.begin(), key.end());
// "eat" → "aet", "tea" → "aet", "ate" → "aet"
```
**Time per string:** O(k log k) where k = string length

### Option 2: Character Count (faster for long strings)
```cpp
std::string key(26, '0');
for (char c : str) key[c - 'a']++;
// "eat" → "1001...10001..." (a:1, e:1, t:1)
```
**Time per string:** O(k)

## Time & Space

| Key Method | Time | Space |
|------------|------|-------|
| Sorted | O(n * k log k) | O(n * k) |
| Count | O(n * k) | O(n * k) |

Where n = number of strings, k = max string length

## When to Use Which Key

- **Sorted key**: Simple, works for any character set
- **Count key**: Better for long strings, requires fixed alphabet
- **For interviews**: Sorted is often cleaner to explain

## Common Mistakes

1. **Not handling empty strings**: Empty string is its own canonical form
2. **Using unordered_map with vector<int> key**: Need custom hasher or convert to string
3. **Modifying original strings**: Sort a copy, not the original

## Related Problems

- Valid Anagram (simpler: just compare two strings)
- Find All Anagrams in a String
- Minimum Window Substring

## C++11 Specific

```cpp
// Range-based for with structured bindings (C++17, but show C++11 style)
for (auto& pair : anagramMap) {
    result.push_back(std::move(pair.second));
}

// emplace_back to avoid copies
anagramMap[key].emplace_back(str);
```
