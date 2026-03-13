# Patterns to Recognize - Reverse Bits

## Pattern Category
**Bit-by-Bit Manipulation / Divide and Conquer**

## Recognition Triggers

1. **"Reverse bits"** - Mirror binary representation
2. **"32-bit unsigned"** - Fixed width
3. **"O(1)"** - Possible with bit tricks

## Two Approaches

### 1. Bit-by-Bit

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

### 2. Divide and Conquer (O(1) with constants)

```cpp
uint32_t reverseBits(uint32_t n) {
    n = (n >> 16) | (n << 16);                           // Swap 16-bit halves
    n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8); // Swap 8-bit pairs
    n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4); // Swap 4-bit pairs
    n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2); // Swap 2-bit pairs
    n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1); // Swap 1-bit pairs
    return n;
}
```

## Visual Example (Divide and Conquer)

```
Original:     ABCDEFGH IJKLMNOP QRSTUVWX YZ012345

Swap 16-bit:  QRSTUVWX YZ012345 ABCDEFGH IJKLMNOP
Swap 8-bit:   YZ012345 QRSTUVWX IJKLMNOP ABCDEFGH
Swap 4-bit:   2345YZ01 UVWXQRST MNOPIJKL EFGHABCD
Swap 2-bit:   452367YZ WXUVSTQR OPMNKJIL GHABEFCD
Swap 1-bit:   54326Y7Z XWVUTSRQ PONMLJIK HGBAFEDC
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Bit-by-bit | O(32) = O(1) | O(1) |
| Divide & Conquer | O(1) | O(1) |

## Magic Numbers Explained

```
0xAAAAAAAA = 10101010... (even positions)
0x55555555 = 01010101... (odd positions)
0xCCCCCCCC = 11001100... (pairs of 2)
0x33333333 = 00110011... (other pairs)
0xF0F0F0F0 = 11110000... (nibbles)
0x0F0F0F0F = 00001111... (other nibbles)
```

## Common Mistakes

1. **Signed shift**: Use unsigned to avoid sign extension
2. **Bit count**: Always process all 32 bits
3. **Result initialization**: Start with 0

## Applications

- Network byte order conversion
- Image processing (flip pixels)
- Cryptography

## Related Problems

- Number of 1 Bits
- Bitwise AND of Numbers Range
- Sum of Two Integers
