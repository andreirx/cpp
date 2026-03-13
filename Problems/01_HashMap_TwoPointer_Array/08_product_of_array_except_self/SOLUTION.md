# Product of Array Except Self - Solution

## The Core Insight

For each position i, we need `product of all elements before i` × `product of all elements after i`. Precompute these prefix and suffix products.

## Constraint: No Division

Division would make this trivial:
```
total_product = product of all elements
result[i] = total_product / nums[i]
```
But division is forbidden (and breaks on zeros anyway).

## Approach 1: Two Arrays (Prefix + Suffix)

### Why It Works

```
nums    = [1,  2,  3,  4]
prefix  = [1,  1,  2,  6]    // product of all elements BEFORE i
suffix  = [24, 12, 4,  1]    // product of all elements AFTER i
result  = [24, 12, 8,  6]    // prefix[i] × suffix[i]
```

### Algorithm Steps

```
1. Create prefix array:
   prefix[0] = 1
   prefix[i] = prefix[i-1] × nums[i-1]

2. Create suffix array:
   suffix[n-1] = 1
   suffix[i] = suffix[i+1] × nums[i+1]

3. Create result:
   result[i] = prefix[i] × suffix[i]
```

### Walkthrough Example

```
nums = [1, 2, 3, 4]

Prefix (left to right):
  prefix[0] = 1 (nothing before)
  prefix[1] = prefix[0] × nums[0] = 1 × 1 = 1
  prefix[2] = prefix[1] × nums[1] = 1 × 2 = 2
  prefix[3] = prefix[2] × nums[2] = 2 × 3 = 6
  prefix = [1, 1, 2, 6]

Suffix (right to left):
  suffix[3] = 1 (nothing after)
  suffix[2] = suffix[3] × nums[3] = 1 × 4 = 4
  suffix[1] = suffix[2] × nums[2] = 4 × 3 = 12
  suffix[0] = suffix[1] × nums[1] = 12 × 2 = 24
  suffix = [24, 12, 4, 1]

Result:
  result[0] = 1 × 24 = 24
  result[1] = 1 × 12 = 12
  result[2] = 2 × 4 = 8
  result[3] = 6 × 1 = 6
  result = [24, 12, 8, 6]
```

### Complexity
- Time: O(n) - three passes
- Space: O(n) - two extra arrays

## Approach 2: O(1) Extra Space

### Why It Works

Use output array to store prefix products first. Then accumulate suffix product in a single variable while building final result.

### Algorithm Steps

```
1. Build prefix products in result array:
   result[0] = 1
   result[i] = result[i-1] × nums[i-1]

2. Build suffix on the fly while computing final result:
   suffix = 1
   For i from n-1 to 0:
     result[i] = result[i] × suffix
     suffix = suffix × nums[i]
```

### Walkthrough Example

```
nums = [1, 2, 3, 4]

Pass 1 (prefix into result):
  result = [1, 1, 2, 6]

Pass 2 (multiply by suffix, right to left):
  suffix = 1
  i=3: result[3] = 6 × 1 = 6,   suffix = 1 × 4 = 4
  i=2: result[2] = 2 × 4 = 8,   suffix = 4 × 3 = 12
  i=1: result[1] = 1 × 12 = 12, suffix = 12 × 2 = 24
  i=0: result[0] = 1 × 24 = 24, suffix = 24 × 1 = 24

  result = [24, 12, 8, 6]
```

### Complexity
- Time: O(n) - two passes
- Space: O(1) - excluding output array

## Edge Cases

1. **Contains zero**: [1,2,0,4]
   - result[2] = 1×2×4 = 8 (everything except zero)
   - Others = 0 (product includes zero)

2. **Multiple zeros**: [0,0,3]
   - All results = 0 (product always includes at least one zero)

3. **Two elements**: [2,3] → [3,2]

4. **Negative numbers**: Work correctly (product signs handled naturally)

## Why This Works Mathematically

For position i:
```
result[i] = ∏(j<i) nums[j] × ∏(j>i) nums[j]
          = prefix[i] × suffix[i]
```

Both prefix and suffix exclude nums[i], so their product gives the product of all OTHER elements.

## Common Interview Follow-up

**Q: What if division was allowed?**

```cpp
int total = 1, zeroCount = 0, zeroIdx = -1;
for (int i = 0; i < n; i++) {
    if (nums[i] == 0) { zeroCount++; zeroIdx = i; }
    else total *= nums[i];
}

vector<int> result(n, 0);
if (zeroCount == 0) {
    for (int i = 0; i < n; i++) result[i] = total / nums[i];
} else if (zeroCount == 1) {
    result[zeroIdx] = total;  // Only non-zero position
}
// zeroCount > 1: all zeros
return result;
```

More complex due to zero handling - the no-division approach is actually cleaner.
