# Single Number - Solution

## The Core Insight

XOR has magical properties:
- `a ^ a = 0` (same numbers cancel)
- `a ^ 0 = a` (zero is identity)
- XOR is commutative and associative

XOR all numbers: pairs cancel, single remains.

## Approach: XOR All Elements

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int num : nums) {
        result ^= num;
    }
    return result;
}
```

### Walkthrough Example

```
nums = [4, 1, 2, 1, 2]

result = 0
0 ^ 4 = 4
4 ^ 1 = 5
5 ^ 2 = 7
7 ^ 1 = 6  (1 cancels)
6 ^ 2 = 4  (2 cancels)

Result: 4 (the single number)
```

Binary view:
```
4 = 100
1 = 001
2 = 010
1 = 001
2 = 010
─────────
XOR= 100 = 4
```

## Complexity Analysis

**Time: O(n)** - single pass

**Space: O(1)** - one variable

## Why XOR Works

For any number appearing twice:
```
... ^ a ^ ... ^ a ^ ... = ... ^ (a ^ a) ^ ... = ... ^ 0 ^ ... = ...
```

The pairs cancel out, leaving only the single number.

## Edge Cases

1. **Single element array**: Return that element
2. **Negative numbers**: XOR works on bit representation, handles negatives correctly
3. **Zero in array**: Works (0 ^ x = x)

## Variants

### Two Single Numbers

If two numbers appear once, others twice:
1. XOR all → get a ^ b
2. Find any set bit (differing bit between a and b)
3. Partition numbers by that bit
4. XOR each partition separately

```cpp
vector<int> singleNumber(vector<int>& nums) {
    int xorAll = 0;
    for (int n : nums) xorAll ^= n;

    // Find rightmost set bit
    int diffBit = xorAll & (-xorAll);

    int a = 0, b = 0;
    for (int n : nums) {
        if (n & diffBit) a ^= n;
        else b ^= n;
    }
    return {a, b};
}
```

### Single Number III (Appears Once, Others Three Times)

Count bits: each bit position sums to multiple of 3 (from triples) plus 0 or 1 (from single).

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int bitSum = 0;
        for (int n : nums) {
            bitSum += (n >> i) & 1;
        }
        result |= (bitSum % 3) << i;
    }
    return result;
}
```

## Why Not HashMap?

HashMap works (count frequencies) but uses O(n) space.
XOR achieves O(1) space - elegant mathematical solution.

## XOR Properties Summary

| Property | Example |
|----------|---------|
| Self-inverse | a ^ a = 0 |
| Identity | a ^ 0 = a |
| Commutative | a ^ b = b ^ a |
| Associative | (a ^ b) ^ c = a ^ (b ^ c) |
