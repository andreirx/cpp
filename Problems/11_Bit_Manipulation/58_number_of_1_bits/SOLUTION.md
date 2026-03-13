# Number of 1 Bits (Hamming Weight) - Solution

## The Core Insight

Count set bits in binary representation. Two clever approaches: check each bit, or repeatedly clear the lowest set bit.

## Approach 1: Check Each Bit

```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    for (int i = 0; i < 32; i++) {
        if (n & (1 << i)) count++;
    }
    return count;
}
```

Or with right shift:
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

**Time: O(32) = O(1)**

## Approach 2: Brian Kernighan's Algorithm

### Key Trick

`n & (n - 1)` clears the lowest set bit.

```
n     = 1100
n-1   = 1011
n&(n-1)= 1000  (lowest 1 cleared)
```

### Algorithm

```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // Clear lowest set bit
        count++;
    }
    return count;
}
```

**Time: O(number of 1 bits)**

Better when few bits are set.

### Walkthrough Example

```
n = 11 (binary: 1011)

Iteration 1: n = 1011 & 1010 = 1010, count = 1
Iteration 2: n = 1010 & 1001 = 1000, count = 2
Iteration 3: n = 1000 & 0111 = 0000, count = 3

Result: 3
```

## Approach 3: Lookup Table

Precompute count for all byte values (0-255):

```cpp
int popcount[256];  // Precomputed

int hammingWeight(uint32_t n) {
    return popcount[n & 0xFF]
         + popcount[(n >> 8) & 0xFF]
         + popcount[(n >> 16) & 0xFF]
         + popcount[(n >> 24) & 0xFF];
}
```

**Time: O(1)** with 256-byte table

## C++ Built-in

```cpp
int count = __builtin_popcount(n);  // GCC/Clang
```

Uses hardware instruction if available.

## Edge Cases

1. **n = 0**: Return 0
2. **n = 0xFFFFFFFF**: Return 32
3. **Power of 2**: Return 1

## Why `n & (n-1)` Clears Lowest Bit

```
n   = ...xyz100...0  (lowest 1 at some position)
n-1 = ...xyz011...1  (borrow flips all lower bits)
AND = ...xyz000...0  (lowest 1 and all below cleared)
```

## Applications

- Error detection (Hamming codes)
- Population count in databases
- Cryptography
- Counting set bits in bitmasks
- Chess programming (bitboards)

## Follow-up: Count Bits for All Numbers 0 to n

```cpp
vector<int> countBits(int n) {
    vector<int> dp(n + 1);
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i >> 1] + (i & 1);
        // Or: dp[i] = dp[i & (i-1)] + 1;
    }
    return dp;
}
```

Uses DP: bits(n) = bits(n/2) + last bit
