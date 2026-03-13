# HashMap / Two Pointer / Array Manipulation

## Relevance

This is the **most fundamental category** and often the first filter in technical interviews. These problems test your ability to:
- Trade space for time (HashMap)
- Process sorted/structured data efficiently (Two Pointer)
- Manipulate arrays in-place with minimal overhead

**In practice**: These patterns appear in asset management, search functionality, data deduplication, and real-time processing where O(n²) is unacceptable.

---

## C++ STL Tools

```cpp
#include <unordered_map>   // O(1) average lookup
#include <unordered_set>   // O(1) membership test
#include <map>             // O(log n) ordered lookup
#include <algorithm>       // sort, reverse, etc.
#include <vector>          // Dynamic arrays

// HashMap patterns
std::unordered_map<int, int> freq;
freq[key]++;                           // Count frequency
if (freq.find(key) != freq.end())      // Check existence
if (freq.count(key))                   // Shorter existence check

// Two pointer setup
int left = 0, right = nums.size() - 1;
while (left < right) { /* converge */ }

// Array manipulation
std::sort(nums.begin(), nums.end());
std::reverse(nums.begin(), nums.end());
```

---

## Detection Patterns

### Use HashMap When:
| Signal | Example |
|--------|---------|
| "Find pair/element with property X" | Two Sum, Group Anagrams |
| "Count occurrences" | Top K Frequent Elements |
| "Check for duplicates" | Contains Duplicate |
| "Need O(1) lookup in unsorted data" | Any frequency counting |
| "Complement/target-based search" | Two Sum (target - current) |

### Use Two Pointer When:
| Signal | Example |
|--------|---------|
| **Array is sorted** or can be sorted | Two Sum II, Three Sum |
| "Find pair with sum/difference" | Two Sum II |
| "Partition or rearrange in-place" | Dutch National Flag |
| "Compare from both ends" | Palindrome check |
| "Avoid O(n²) nested loops" | Three Sum |

### Use Array Manipulation When:
| Signal | Example |
|--------|---------|
| "Do it in-place" | Product Except Self |
| "O(1) extra space" | Rotate array |
| "Prefix/suffix computation" | Product Except Self |

---

## How to Think About These Problems

### The HashMap Mental Model
```
"I need to remember something I've seen before"
     ↓
"What do I need to look up?" → KEY
"What do I need to retrieve?" → VALUE

Examples:
- Two Sum: KEY = number, VALUE = index
- Group Anagrams: KEY = sorted string, VALUE = list of anagrams
- Top K Frequent: KEY = element, VALUE = count
```

### The Two Pointer Mental Model
```
"I have sorted data and need to find combinations"
     ↓
Start:  [1, 2, 3, 4, 5, 6, 7]
         ↑                 ↑
        left             right

Too small? Move left →
Too big?   Move right ←
Found it?  Return or continue
```

### The Prefix/Suffix Mental Model
```
"I need information about all OTHER elements"
     ↓
Compute prefix products: [1, a, ab, abc, abcd]
Compute suffix products: [bcde, cde, de, e, 1]
Result[i] = prefix[i] * suffix[i]
```

---

## Solution Templates

### HashMap: Complement Search
```cpp
std::vector<int> twoSum(std::vector<int>& nums, int target) {
    std::unordered_map<int, int> seen;  // value -> index
    for (int i = 0; i < nums.size(); i++) {
        int complement = target - nums[i];
        if (seen.count(complement)) {
            return {seen[complement], i};
        }
        seen[nums[i]] = i;
    }
    return {};
}
```

### HashMap: Frequency Counting
```cpp
std::unordered_map<T, int> freq;
for (const auto& item : collection) {
    freq[item]++;
}
// Now freq[x] = count of x in collection
```

### Two Pointer: Sorted Array Pair
```cpp
// Array MUST be sorted
int left = 0, right = nums.size() - 1;
while (left < right) {
    int sum = nums[left] + nums[right];
    if (sum == target) {
        // Found it
        return {left, right};
    } else if (sum < target) {
        left++;   // Need larger sum
    } else {
        right--;  // Need smaller sum
    }
}
```

### Two Pointer: Skip Duplicates (Three Sum pattern)
```cpp
std::sort(nums.begin(), nums.end());
for (int i = 0; i < n - 2; i++) {
    if (i > 0 && nums[i] == nums[i-1]) continue;  // Skip duplicates

    int left = i + 1, right = n - 1;
    while (left < right) {
        // Two pointer logic here
        // Don't forget to skip duplicates for left/right too
    }
}
```

---

## Common Mistakes

1. **HashMap: Not handling missing keys**
   ```cpp
   // Wrong: crashes if key doesn't exist
   int val = myMap[key];  // Creates entry if missing!

   // Right: check first
   if (myMap.count(key)) { int val = myMap[key]; }
   ```

2. **Two Pointer: Forgetting to sort**
   ```cpp
   // Wrong: two pointer on unsorted array
   // Right: sort first (unless already sorted)
   std::sort(nums.begin(), nums.end());
   ```

3. **Two Pointer: Infinite loops**
   ```cpp
   // Wrong: not moving pointers
   while (left < right) {
       if (condition) { /* forgot left++ or right-- */ }
   }
   ```

4. **Duplicates: Not skipping them**
   ```cpp
   // For unique results, skip consecutive duplicates
   while (left < right && nums[left] == nums[left + 1]) left++;
   ```

---

## Complexity Quick Reference

| Pattern | Time | Space |
|---------|------|-------|
| HashMap lookup | O(1) avg | O(n) |
| Two Pointer (sorted) | O(n) | O(1) |
| Sort + Two Pointer | O(n log n) | O(1) or O(n) |
| Prefix/Suffix | O(n) | O(n) or O(1) |

---

## Interview Tips

1. **Clarify first**: "Is the array sorted?" changes everything
2. **State complexity goals**: "I'm aiming for O(n) time using a hash map"
3. **Handle edge cases**: Empty array, single element, all duplicates
4. **Two Sum is the gateway**: Master it completely—many problems reduce to it

---

## Problems in This Category

| # | Problem | Primary Pattern |
|---|---------|-----------------|
| 01 | Two Sum | HashMap complement |
| 02 | Two Sum II (Sorted) | Two Pointer |
| 03 | Three Sum | Sort + Two Pointer |
| 04 | Group Anagrams | HashMap grouping |
| 05 | Top K Frequent Elements | HashMap + Heap/Bucket |
| 06 | Valid Anagram | HashMap/Array counting |
| 07 | Contains Duplicate | HashSet |
| 08 | Product Except Self | Prefix/Suffix |
