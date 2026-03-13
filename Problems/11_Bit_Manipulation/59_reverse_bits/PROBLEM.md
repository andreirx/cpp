# Reverse Bits

**Difficulty:** Easy
**Category:** Bit Manipulation

## Problem Statement
Reverse bits of a 32-bit unsigned integer.

## Solution
```cpp
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}
```

Build result bit by bit: shift result left, add lowest bit of n, shift n right.
