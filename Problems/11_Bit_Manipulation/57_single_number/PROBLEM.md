# Single Number

**Difficulty:** Easy
**Category:** Bit Manipulation

## Problem Statement
Every element appears twice except one. Find the single one.

## Key Insight
XOR trick: a ^ a = 0, a ^ 0 = a. XOR all elements, duplicates cancel out.

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int num : nums) {
        result ^= num;
    }
    return result;
}
```

Know this trick cold.
