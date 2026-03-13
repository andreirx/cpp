# Missing Number

**Difficulty:** Easy
**Category:** Bit Manipulation, Math

## Problem Statement
Given array of n distinct numbers in [0, n], find the missing one.

## Solutions

### XOR Approach
```cpp
int missingNumber(vector<int>& nums) {
    int xorVal = nums.size();
    for (int i = 0; i < nums.size(); i++) {
        xorVal ^= i ^ nums[i];
    }
    return xorVal;
}
```
XOR of [0..n] and array elements leaves only missing number.

### Sum Formula
```cpp
int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int expected = n * (n + 1) / 2;
    int actual = accumulate(nums.begin(), nums.end(), 0);
    return expected - actual;
}
```
