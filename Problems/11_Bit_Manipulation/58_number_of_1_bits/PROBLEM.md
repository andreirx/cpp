# Number of 1 Bits (Hamming Weight)

**Difficulty:** Easy
**Category:** Bit Manipulation

## Problem Statement
Return the number of '1' bits in an unsigned integer.

## Solutions

### Approach 1: Check each bit
```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}
```

### Approach 2: Brian Kernighan's - O(number of 1s)
```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // Removes lowest set bit
        count++;
    }
    return count;
}
```

`n & (n-1)` clears the lowest set bit.
