# Reverse Bits - Solution

## The Core Insight

Extract bits from one end of input, build result from the other end. Process all 32 bits.

## Approach 1: Bit by Bit

```cpp
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result <<= 1;           // Make room for new bit
        result |= (n & 1);      // Add lowest bit of n
        n >>= 1;                // Move to next bit
    }
    return result;
}
```

### Walkthrough Example

```
n = 43261596 = 00000010100101000001111010011100

Iteration 1: result = 0, add bit 0 of n (0), result = 0
Iteration 2: result << 1 = 0, add bit 1 of n (0), result = 0
...
After 32 iterations: result = 964176192
= 00111001011110000010100101000000
```

## Approach 2: Swap in Groups (Divide and Conquer)

Swap halves, then quarters, then bytes, etc.:

```cpp
uint32_t reverseBits(uint32_t n) {
    n = (n >> 16) | (n << 16);                            // Swap 16-bit halves
    n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8); // Swap bytes
    n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4); // Swap nibbles
    n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2); // Swap pairs
    n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1); // Swap bits
    return n;
}
```

### How It Works

```
Original:    ABCDEFGHIJKLMNOPQRSTUVWXYZ123456
After 16:    QRSTUVWXYZ123456ABCDEFGHIJKLMNOP
After 8:    YZ123456QRSTUVWXGHIJKLMNOPABCDEF
...
Final:       654321ZYXWVUTSRQPONMLKJIHGFEDCBA
```

**Time: O(1)** - fixed number of operations

## Approach 3: Lookup Table

```cpp
uint8_t reverseTable[256];  // Precomputed reversed bytes

uint32_t reverseBits(uint32_t n) {
    return (reverseTable[n & 0xFF] << 24) |
           (reverseTable[(n >> 8) & 0xFF] << 16) |
           (reverseTable[(n >> 16) & 0xFF] << 8) |
           (reverseTable[(n >> 24) & 0xFF]);
}
```

**Time: O(1)** with 256-byte table

## Complexity Analysis

All approaches: **Time O(1)**, **Space O(1)**

Approach 2 has fewer operations in practice.

## Edge Cases

1. **n = 0**: Return 0
2. **n = 0xFFFFFFFF**: Return 0xFFFFFFFF (palindrome)
3. **n = 1**: Return 0x80000000

## Follow-up: Called Many Times

Use lookup table (Approach 3). Precompute 256-entry table for byte reversal. Each call does 4 lookups + bit operations.

## Bit Masks Explained

```
0xAAAAAAAA = 10101010... (odd bits)
0x55555555 = 01010101... (even bits)
0xCCCCCCCC = 11001100... (pairs pattern)
0x33333333 = 00110011... (pairs pattern inverted)
0xF0F0F0F0 = 11110000... (nibbles pattern)
0x0F0F0F0F = 00001111... (nibbles pattern inverted)
0xFF00FF00 = bytes pattern
0x00FF00FF = bytes pattern inverted
```

## Application

- Network byte order conversion
- Graphics transformations
- Certain hash functions
- Cryptographic operations
