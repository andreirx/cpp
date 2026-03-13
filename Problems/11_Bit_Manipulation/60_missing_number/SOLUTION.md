# Missing Number - Solution

## The Core Insight

Two elegant approaches: XOR or Sum formula. Both leverage mathematical properties for O(1) space.

## Approach 1: XOR

### Why It Works

XOR array indices 0 to n with array values. Each number appears twice (once as index, once as value) EXCEPT the missing one.

```
indices: 0, 1, 2, 3
values:  3, 0, 1, ?

XOR all: 0^1^2^3 ^ 3^0^1 = 2 (the missing number)
```

```cpp
int missingNumber(vector<int>& nums) {
    int result = nums.size();  // Start with n (which isn't an index)
    for (int i = 0; i < nums.size(); i++) {
        result ^= i ^ nums[i];
    }
    return result;
}
```

## Approach 2: Sum Formula

### Why It Works

Sum of 0 to n = n(n+1)/2
Actual sum = sum of array
Missing = expected - actual

```cpp
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int expectedSum = n * (n + 1) / 2;
    int actualSum = 0;
    for (int num : nums) {
        actualSum += num;
    }
    return expectedSum - actualSum;
}
```

Or combined:
```cpp
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int sum = n * (n + 1) / 2;
    for (int num : nums) sum -= num;
    return sum;
}
```

## Complexity Analysis

Both approaches:
- **Time: O(n)**
- **Space: O(1)**

## Comparison

| Approach | Pros | Cons |
|----------|------|------|
| XOR | No overflow risk | Less intuitive |
| Sum | Intuitive | Potential overflow for large n |

For large n, use XOR or `long long` for sum.

## Edge Cases

1. **Missing 0**: [1] → return 0
2. **Missing n**: [0] → return 1
3. **n = 0**: [] → return 0 (empty array, missing 0)

## Alternative Approaches

### Sort + Linear Search: O(n log n)
```cpp
sort(nums.begin(), nums.end());
for (int i = 0; i < nums.size(); i++) {
    if (nums[i] != i) return i;
}
return nums.size();
```

### HashSet: O(n) time, O(n) space
```cpp
unordered_set<int> numSet(nums.begin(), nums.end());
for (int i = 0; i <= nums.size(); i++) {
    if (!numSet.count(i)) return i;
}
```

### Binary Search on Sorted: O(n log n) or O(log n) if pre-sorted

XOR and Sum are clearly superior.

## Walkthrough (XOR)

```
nums = [3, 0, 1], n = 3

result = 3 (start with n)
i=0: result = 3 ^ 0 ^ 3 = 0
i=1: result = 0 ^ 1 ^ 0 = 1
i=2: result = 1 ^ 2 ^ 1 = 2

Missing: 2
```

## Walkthrough (Sum)

```
nums = [3, 0, 1], n = 3

expected = 3 * 4 / 2 = 6
actual = 3 + 0 + 1 = 4
missing = 6 - 4 = 2
```
