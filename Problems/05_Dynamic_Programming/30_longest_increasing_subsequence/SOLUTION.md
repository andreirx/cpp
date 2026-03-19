# Longest Increasing Subsequence - Solution

## The Core Insight

`dp[i]` = length of LIS ending at index i. For each element, look at all previous elements - if smaller, we can extend that subsequence.

## Approach 1: O(n²) DP

### Recurrence

```
dp[i] = 1 + max(dp[j]) for all j < i where nums[j] < nums[i]
```

### Algorithm Steps

```
1. dp[n] all initialized to 1 (each element is LIS of length 1)
2. For i from 1 to n-1:
   For j from 0 to i-1:
     If nums[j] < nums[i]:
       dp[i] = max(dp[i], dp[j] + 1)
3. Return max(dp)
```

### Walkthrough Example

```
nums = [10, 9, 2, 5, 3, 7, 101, 18]

dp[0] = 1  (just 10)
dp[1] = 1  (just 9, 9 < 10 doesn't help)
dp[2] = 1  (just 2)
dp[3] = 2  (2,5 - extends from dp[2])
dp[4] = 2  (2,3 - extends from dp[2])
dp[5] = 3  (2,5,7 or 2,3,7 - extends from dp[3] or dp[4])
dp[6] = 4  (2,5,7,101 - extends from dp[5])
dp[7] = 4  (2,5,7,18 or 2,3,7,18 - extends from dp[5])

max(dp) = 4
```

### Complexity
- Time: O(n²)
- Space: O(n)

## Approach 2: O(n log n) with Binary Search

### Key Insight

Maintain an array `tails` where `tails[len]` = smallest ending element of all increasing subsequences with length `len+1`.

### Why This Works

For a subsequence of length k, we want the smallest possible ending element. This leaves room for more elements to extend it.

### Algorithm Steps

```
tails = []  // Dynamic array

For each num:
  pos = binary_search(tails, num)  // First element >= num
  If pos == tails.length:
    tails.append(num)  // Extend longest subsequence
  Else:
    tails[pos] = num   // Replace with smaller element

Return tails.length
```

### Walkthrough Example

```
nums = [10, 9, 2, 5, 3, 7, 101, 18]

num=10:  tails=[], append → [10]
num=9:   pos=0 (9<10), replace → [9]
num=2:   pos=0 (2<9), replace → [2]
num=5:   pos=1 (5>2), append → [2,5]
num=3:   pos=1 (3<5), replace → [2,3]
num=7:   pos=2 (7>3), append → [2,3,7]
num=101: pos=3, append → [2,3,7,101]
num=18:  pos=3 (18<101), replace → [2,3,7,18]

tails.length = 4
```

### Critical Note

`tails` is NOT the actual LIS! It's a helper structure where:
- Length of `tails` = length of LIS
- Elements are smallest endings for each length
- Not necessarily a valid subsequence from input

### Why `tails` Is Always Sorted

This invariant is critical — binary search requires it. The proof is by
induction on the operations.

**Claim:** After processing each element, `tails[0] < tails[1] < ... <
tails[k-1]` (strictly increasing).

**Base case:** After the first element, `tails` has one element. Trivially
sorted.

**Inductive step:** Assume `tails` is sorted before processing `num`.

- **Case 1: `num` appends** (`num > tails.back()`). The new last element is
  larger than all existing elements. Still sorted.

- **Case 2: `num` replaces `tails[pos]`** where `pos` is the first index
  with `tails[pos] >= num`. By definition:
  - `tails[pos-1] < num` (otherwise pos would be earlier)
  - `num <= tails[pos]` (that is why pos was chosen)
  - `num <= tails[pos] < tails[pos+1]` (from the old sorted order)

  After replacing: `tails[pos-1] < num <= tails[pos+1]`. The array remains
  sorted, and in fact `num` is a tighter (smaller or equal) bound than the
  old `tails[pos]`.

### Why `tails.length` Equals the LIS Length

**`tails.length` never exceeds the true LIS length:** Each append operation
requires `num > tails.back()`, meaning `num` extends the longest subsequence
found so far. The append only happens when `num` is genuinely larger than the
best ending element at every length — so there EXISTS a valid increasing
subsequence of the new length (each `tails[i]` corresponds to a real
subsequence that produced it).

**`tails.length` is not less than the true LIS length:** The replacement
operation `tails[pos] = num` makes `tails[pos]` smaller (or equal), which
can only HELP future appends happen sooner. No replacement ever reduces the
length of `tails`. And if a longer increasing subsequence exists in the
input, the algorithm will eventually encounter its final element, which must
be larger than all elements in any shorter subsequence — triggering an append.

**Invariant summary:** `tails[i]` is the smallest value that can end an
increasing subsequence of length `i+1` using elements seen so far. The
replacement operation optimizes future extensibility without destroying any
achieved length.

### Why `lower_bound` and Not `upper_bound`

`lower_bound` finds the first element `>= num`. This ensures STRICTLY
increasing subsequences: if `num` equals `tails[pos]`, we replace (no-op
effectively) rather than append. Using `upper_bound` (first element `> num`)
would allow equal elements in the subsequence, producing longest
NON-DECREASING subsequences instead.

### Complexity
- Time: O(n log n)
- Space: O(n)

## C++ Implementation (Binary Search)

```cpp
int lengthOfLIS(vector<int>& nums) {
    vector<int> tails;

    for (int num : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), num);
        if (it == tails.end()) {
            tails.push_back(num);
        } else {
            *it = num;
        }
    }

    return tails.size();
}
```

## Edge Cases

1. **Empty array**: Return 0
2. **All decreasing**: Return 1 (each element alone)
3. **All equal**: Return 1 (no strict increase)
4. **Already sorted**: Return n

## Follow-up: Recover Actual LIS

For O(n²): Track predecessor, backtrack from max index.

For O(n log n): Track parent pointers during construction.

```cpp
vector<int> parent(n, -1);
vector<int> indices;  // indices[len] = index of smallest ending

for (int i = 0; i < n; i++) {
    auto it = lower_bound(indices.begin(), indices.end(), i,
        [&](int a, int b) { return nums[a] < nums[b]; });

    if (it != indices.begin()) {
        parent[i] = *prev(it);
    }

    if (it == indices.end()) indices.push_back(i);
    else *it = i;
}

// Backtrack from indices.back() using parent
```

## Variants

| Variant | Change |
|---------|--------|
| Non-strictly increasing | Use `upper_bound` instead of `lower_bound` |
| Longest Decreasing | Reverse array or negate comparison |
| Number of LIS | Track count at each dp[i] |
| Print all LIS | Backtrack all paths |
