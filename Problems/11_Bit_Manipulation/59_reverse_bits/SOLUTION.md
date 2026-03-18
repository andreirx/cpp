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

### Why This Produces a Reversal

Reversing a sequence is equivalent to recursively swapping halves at every scale.
For 8 bits (ABCDEFGH → HGFEDCBA):

```
Step 1 - Swap 4-bit halves:     ABCDEFGH → EFGHABCD
Step 2 - Swap 2-bit pairs:      EFGHABCD → GHEFCDAB
Step 3 - Swap adjacent bits:    GHEFCDAB → HGFEDCBA  ✓ reversed
```

**Why this works:** Consider where bit A (originally at position 7, the MSB) needs
to end up: position 0. In binary, position 7 = 111, position 0 = 000. Each swap
level flips one bit of the position index:
- Swap halves: flips the highest position bit (7=111 → 011=3)
- Swap pairs:  flips the middle position bit (3=011 → 001=1)
- Swap bits:   flips the lowest position bit (1=001 → 000=0)

After all three flips: 111 → 000. Every bit's position index is fully inverted,
which is exactly what reversal means.

**How each mask+shift step works (using the pair-swap as example):**

```
Input:        G H E F C D A B

Mask 0xAA   = 1 0 1 0 1 0 1 0    (selects odd-position bits)
n & 0xAA    = G 0 E 0 C 0 A 0    (extract odd bits)
>> 1        = 0 G 0 E 0 C 0 A    (move odd→even positions)

Mask 0x55   = 0 1 0 1 0 1 0 1    (selects even-position bits)
n & 0x55    = 0 H 0 F 0 D 0 B    (extract even bits)
<< 1        = H 0 F 0 D 0 B 0    (move even→odd positions)

OR combine  = H G F E D C B A    ← each pair swapped
```

Each step applies the same pattern at its scale: extract one group with a mask,
shift it to the other position, extract the complementary group, shift it the
other way, OR the results together. Five steps for 32 bits because 2^5 = 32.

**Time: O(1)** - fixed 5 operations regardless of input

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
