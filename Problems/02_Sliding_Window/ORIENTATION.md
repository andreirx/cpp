# Sliding Window

## Relevance

Sliding window is the **go-to technique for subarray/substring problems**. It transforms O(n²) or O(n³) brute force into O(n) by maintaining a "window" that expands and contracts as you traverse.

**In practice**: Video frame analysis, audio buffer processing, real-time analytics, text search, and any scenario where you need to analyze contiguous sequences efficiently.

---

## C++ STL Tools

```cpp
#include <unordered_map>   // Character/element frequency
#include <unordered_set>   // Unique element tracking
#include <string>          // String manipulation
#include <algorithm>       // max, min

// Window boundaries
int left = 0, right = 0;

// Frequency tracking
std::unordered_map<char, int> window;
window[s[right]]++;        // Add to window
window[s[left]]--;         // Remove from window
if (window[s[left]] == 0) window.erase(s[left]);  // Clean up

// Running calculations
int windowSum = 0;
windowSum += nums[right];  // Expand
windowSum -= nums[left];   // Contract
```

---

## Detection Patterns

### Fixed-Size Window
| Signal | Example |
|--------|---------|
| "Maximum/minimum sum of K elements" | Max Sum Subarray of Size K |
| "Average of subarrays of size K" | Moving average |
| "Any K consecutive elements" | Fixed window problems |

### Variable-Size Window
| Signal | Example |
|--------|---------|
| "Longest/shortest substring with property X" | Longest Without Repeating |
| "Minimum window containing..." | Minimum Window Substring |
| "At most K distinct..." | Longest with K Distinct |
| "Subarray with sum equals/exceeds..." | Minimum Size Subarray Sum |

### Key Phrases to Watch For
- "contiguous subarray"
- "substring"
- "consecutive elements"
- "sliding"
- "window"
- "longest/shortest"
- "at most K"
- "containing all"

---

## How to Think About These Problems

### The Window Mental Model

```
String: [A B C D E F G H I J]
         ↑     ↑
        left  right
        └──────┘
         window

EXPAND:  Move right →, add element to window state
CONTRACT: Move left →, remove element from window state
```

### Fixed-Size Window Thinking
```
1. Initialize window with first K elements
2. Slide: remove leftmost, add new rightmost
3. Update answer at each position

Window of size 3:
[A B C] D E F G    → compute
 A [B C D] E F G   → remove A, add D, compute
   A B [C D E] F G → remove B, add E, compute
```

### Variable-Size Window Thinking
```
1. Expand right until window is VALID (or INVALID)
2. Contract left until window is INVALID (or VALID)
3. Update answer when window is in desired state
4. Repeat until right reaches end

For "longest valid":
   - Expand while valid
   - When invalid, contract until valid again
   - Track max length when valid

For "shortest valid":
   - Expand until valid
   - Contract while still valid (tracking min)
   - When invalid, expand again
```

---

## Solution Templates

### Fixed-Size Window
```cpp
int maxSumSubarray(std::vector<int>& nums, int k) {
    int windowSum = 0;
    int maxSum = INT_MIN;

    for (int i = 0; i < nums.size(); i++) {
        windowSum += nums[i];          // Add incoming element

        if (i >= k - 1) {              // Window is full
            maxSum = std::max(maxSum, windowSum);
            windowSum -= nums[i - k + 1];  // Remove outgoing element
        }
    }
    return maxSum;
}
```

### Variable Window: Longest Valid
```cpp
int longestSubstringWithoutRepeating(std::string& s) {
    std::unordered_set<char> window;
    int left = 0, maxLen = 0;

    for (int right = 0; right < s.size(); right++) {
        // Contract while invalid (duplicate exists)
        while (window.count(s[right])) {
            window.erase(s[left]);
            left++;
        }

        // Expand: add current character
        window.insert(s[right]);

        // Update answer (window is valid here)
        maxLen = std::max(maxLen, right - left + 1);
    }
    return maxLen;
}
```

### Variable Window: Shortest Valid (Minimum Window Substring)
```cpp
std::string minWindow(std::string& s, std::string& t) {
    std::unordered_map<char, int> need, have;
    for (char c : t) need[c]++;

    int required = need.size();
    int formed = 0;
    int left = 0;
    int minLen = INT_MAX, minStart = 0;

    for (int right = 0; right < s.size(); right++) {
        // Expand
        char c = s[right];
        have[c]++;
        if (need.count(c) && have[c] == need[c]) {
            formed++;
        }

        // Contract while valid
        while (formed == required) {
            // Update answer
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                minStart = left;
            }

            // Remove left character
            char leftChar = s[left];
            have[leftChar]--;
            if (need.count(leftChar) && have[leftChar] < need[leftChar]) {
                formed--;
            }
            left++;
        }
    }

    return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
}
```

### Variable Window: At Most K Distinct
```cpp
int longestWithKDistinct(std::string& s, int k) {
    std::unordered_map<char, int> freq;
    int left = 0, maxLen = 0;

    for (int right = 0; right < s.size(); right++) {
        freq[s[right]]++;

        // Contract while too many distinct
        while (freq.size() > k) {
            freq[s[left]]--;
            if (freq[s[left]] == 0) freq.erase(s[left]);
            left++;
        }

        maxLen = std::max(maxLen, right - left + 1);
    }
    return maxLen;
}
```

---

## Common Mistakes

1. **Off-by-one in window size**
   ```cpp
   // Window length is: right - left + 1, NOT right - left
   int len = right - left + 1;
   ```

2. **Forgetting to clean up zero counts**
   ```cpp
   // Wrong: leaves zero entries in map
   freq[c]--;

   // Right: remove if zero
   freq[c]--;
   if (freq[c] == 0) freq.erase(c);
   ```

3. **Wrong shrink condition**
   ```cpp
   // For "longest valid": shrink while INVALID
   // For "shortest valid": shrink while VALID
   ```

4. **Not updating answer at right time**
   ```cpp
   // "Longest valid": update AFTER ensuring valid
   // "Shortest valid": update BEFORE shrinking makes invalid
   ```

---

## Complexity Analysis

| Approach | Time | Space |
|----------|------|-------|
| Brute Force | O(n²) or O(n³) | O(1) |
| Sliding Window | O(n) | O(k) where k = alphabet/distinct |

**Why O(n)?** Each element is added once (right pointer) and removed at most once (left pointer). Total operations ≤ 2n.

---

## Pattern Variations

### Counting Subarrays with Property
```cpp
// "Exactly K" = "At Most K" - "At Most K-1"
int exactlyK(vector<int>& nums, int k) {
    return atMostK(nums, k) - atMostK(nums, k - 1);
}
```

### Sliding Window Maximum (with Deque)
```cpp
// Maintain decreasing deque of indices
std::deque<int> dq;
for (int i = 0; i < nums.size(); i++) {
    // Remove elements outside window
    while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
    // Remove smaller elements (won't be max)
    while (!dq.empty() && nums[dq.back()] < nums[i]) dq.pop_back();
    dq.push_back(i);
    // dq.front() is index of maximum in current window
}
```

---

## Interview Tips

1. **Start by clarifying**: "Is this about contiguous elements?" → Sliding window
2. **Identify window type**: Fixed size or variable size?
3. **Define valid/invalid**: What makes a window acceptable?
4. **State the invariant**: "At any point, my window maintains..."
5. **Trace through example**: Draw the window expanding/contracting

---

## Problems in This Category

| # | Problem | Window Type | Key Insight |
|---|---------|-------------|-------------|
| 09 | Longest Substring Without Repeating | Variable | Contract when duplicate |
| 10 | Minimum Window Substring | Variable | Expand until valid, contract while valid |
| 11 | Max Sum Subarray Size K | Fixed | Slide and update |
| 12 | Longest Repeating Char Replacement | Variable | Window valid if len - maxFreq ≤ k |
| 13 | Permutation in String | Fixed | Window size = pattern length |
