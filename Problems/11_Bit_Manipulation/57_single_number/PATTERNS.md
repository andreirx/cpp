# Patterns to Recognize - Single Number

## Pattern Category
**XOR Bit Manipulation**

## Recognition Triggers

1. **"Every element appears twice except one"** - XOR trick
2. **"O(1) space"** - Can't use hash set
3. **"Find single element"** - XOR cancellation

## Key Insight: XOR Properties

```
a ^ a = 0  (same numbers cancel)
a ^ 0 = a  (zero is identity)
a ^ b ^ a = b  (order doesn't matter)
```

## The Template

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int num : nums) {
        result ^= num;
    }
    return result;
}
```

## Why It Works

```
nums = [4, 1, 2, 1, 2]

0 ^ 4 = 4
4 ^ 1 = 5
5 ^ 2 = 7
7 ^ 1 = 6
6 ^ 2 = 4

All pairs canceled, leaving 4!
```

## Time & Space Complexity

- Time: O(n)
- Space: O(1)

## Variations

| Problem | Elements Appear | Solution |
|---------|-----------------|----------|
| Single Number | 2 times, one 1 time | XOR all |
| Single Number II | 3 times, one 1 time | Count bits mod 3 |
| Single Number III | 2 times, two 1 time | XOR + partition |

## Single Number II (appears 3 times)

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int count = 0;
        for (int num : nums) {
            count += (num >> i) & 1;
        }
        if (count % 3) result |= (1 << i);
    }
    return result;
}
```

## Common Mistakes

1. **Overflow concerns**: XOR works fine with any integers
2. **Order matters**: It doesn't! XOR is commutative and associative

## Related Problems

- Single Number II
- Single Number III
- Missing Number (XOR with indices)
