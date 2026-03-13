# Patterns to Recognize - Missing Number

## Pattern Category
**XOR or Math Formula**

## Recognition Triggers

1. **"Missing one number"** - Exactly one missing
2. **"Range [0, n]"** - Known complete set
3. **"O(1) space"** - Can't use extra array

## Two Approaches

### 1. XOR Approach

```cpp
int missingNumber(vector<int>& nums) {
    int result = nums.size();  // Start with n
    for (int i = 0; i < nums.size(); i++) {
        result ^= i ^ nums[i];
    }
    return result;
}
```

### 2. Sum Formula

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

## Why XOR Works

```
nums = [3, 0, 1] (missing 2)

XOR all indices: 0 ^ 1 ^ 2 = 3
XOR all values:  3 ^ 0 ^ 1 = 2
XOR both:        3 ^ 2 = 1... wait

Better: result = n (3)
3 ^ (0 ^ 3) ^ (1 ^ 0) ^ (2 ^ 1)
= 3 ^ 3 ^ 0 ^ 0 ^ 1 ^ 2 ^ 1
= 2 (only missing number remains)
```

## Why Sum Formula Works

```
nums = [3, 0, 1], n = 3

Expected: 0+1+2+3 = 6
Actual: 3+0+1 = 4
Missing: 6-4 = 2
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| XOR | O(n) | O(1) |
| Sum | O(n) | O(1) |

## When to Use Which?

- **XOR**: Cleaner for "find single/missing" problems
- **Sum**: Risk of integer overflow for large n

## Overflow Handling for Sum

```cpp
// Alternative: subtract as we go
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int diff = n;  // Start with n
    for (int i = 0; i < n; i++) {
        diff += i - nums[i];  // Never grows too large
    }
    return diff;
}
```

## Common Mistakes

1. **Off-by-one**: Range is [0, n], not [0, n-1]
2. **XOR initialization**: Start with n, not 0
3. **Overflow**: Use subtraction or XOR to avoid

## Related Problems

- Single Number
- Find All Numbers Disappeared in Array
- First Missing Positive
