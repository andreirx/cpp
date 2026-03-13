# Bit Manipulation

## Relevance

Bit manipulation achieves **O(1) operations** on individual bits, enabling space-efficient solutions and blazing-fast computations. Many problems that seem to require O(n) space can be solved in O(1) with bit tricks.

**In practice**: Feature flags, image processing (alpha channels), compression, encoding/decoding, permissions systems, and low-level optimizations.

---

## C++ Bit Operations

```cpp
#include <bitset>          // For visualization
#include <climits>         // INT_MAX, etc.

// Basic operators
a & b      // AND: both bits 1
a | b      // OR: either bit 1
a ^ b      // XOR: bits different
~a         // NOT: flip all bits
a << n     // Left shift: multiply by 2^n
a >> n     // Right shift: divide by 2^n

// Common operations
x & 1              // Check if odd
x & (x - 1)        // Clear lowest set bit
x | (x + 1)        // Set lowest clear bit
x ^ x              // Always 0
x ^ 0              // Always x
x & (-x)           // Isolate lowest set bit
__builtin_popcount(x)     // Count set bits (GCC)
__builtin_clz(x)          // Count leading zeros
__builtin_ctz(x)          // Count trailing zeros
```

---

## Detection Patterns

### Bit Manipulation Signals
| Signal | Example |
|--------|---------|
| "Single number among duplicates" | Single Number |
| "Power of two" | Power checking |
| "Count bits" | Number of 1 bits |
| "Reverse bits" | Bit reversal |
| "Without extra space" | Often bit tricks |
| "XOR" mentioned | Usually bit manipulation |
| "Binary representation" | Bit-level thinking |

### Keywords
- "bit", "binary"
- "XOR", "AND", "OR"
- "single", "unique"
- "power of 2"
- "reverse bits"
- "no extra memory"

---

## How to Think About These Problems

### The Bit Mental Model

```
Number 13 in binary:
Position:  7  6  5  4  3  2  1  0
Bit:       0  0  0  0  1  1  0  1
Value:                 8 +4   +1 = 13

Each position is a power of 2
Rightmost bit (position 0) = 2^0 = 1
```

### XOR Properties (Most Important!)

```
XOR Truth Table:
0 ^ 0 = 0    (same → 0)
1 ^ 1 = 0    (same → 0)
0 ^ 1 = 1    (different → 1)
1 ^ 0 = 1    (different → 1)

Key Properties:
a ^ a = 0       (self-cancellation)
a ^ 0 = a       (identity)
a ^ b = b ^ a   (commutative)
(a ^ b) ^ c = a ^ (b ^ c)  (associative)

Application: Find single number
[2, 3, 2, 4, 3] → 2^3^2^4^3 = (2^2)^(3^3)^4 = 0^0^4 = 4
```

### Bit Masks

```
Check bit i:    (x >> i) & 1
Set bit i:      x | (1 << i)
Clear bit i:    x & ~(1 << i)
Toggle bit i:   x ^ (1 << i)

Check if power of 2: x & (x-1) == 0
Get lowest set bit:  x & (-x)
Clear lowest set bit: x & (x-1)
```

### Two's Complement (Negative Numbers)

```
-x = ~x + 1

Example: -5 in 8-bit
5  = 0000 0101
~5 = 1111 1010
-5 = 1111 1011 (add 1)

Key insight: x & (-x) isolates lowest set bit
```

---

## Solution Templates

### Single Number (Find Unique)
```cpp
int singleNumber(std::vector<int>& nums) {
    int result = 0;
    for (int num : nums) {
        result ^= num;  // XOR cancels duplicates
    }
    return result;
}
```

### Number of 1 Bits (Hamming Weight)
```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        count += n & 1;  // Check lowest bit
        n >>= 1;         // Shift right
    }
    return count;
}

// Faster: Brian Kernighan's Algorithm
int hammingWeight_fast(uint32_t n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // Clear lowest set bit
        count++;
    }
    return count;
}

// Fastest: Built-in (if available)
int hammingWeight_builtin(uint32_t n) {
    return __builtin_popcount(n);
}
```

### Reverse Bits
```cpp
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result <<= 1;           // Make room
        result |= (n & 1);      // Add lowest bit
        n >>= 1;                // Shift input
    }
    return result;
}

// Divide and conquer (faster)
uint32_t reverseBits_fast(uint32_t n) {
    n = (n >> 16) | (n << 16);                           // Swap halves
    n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8);  // Swap bytes
    n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4);  // Swap nibbles
    n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2);  // Swap pairs
    n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1);  // Swap bits
    return n;
}
```

### Missing Number
```cpp
int missingNumber(std::vector<int>& nums) {
    int n = nums.size();
    int xorAll = 0;

    // XOR all indices (0 to n)
    for (int i = 0; i <= n; i++) {
        xorAll ^= i;
    }

    // XOR all numbers in array
    for (int num : nums) {
        xorAll ^= num;
    }

    return xorAll;  // Only missing number remains
}

// Alternative: Sum formula
int missingNumber_sum(std::vector<int>& nums) {
    int n = nums.size();
    int expectedSum = n * (n + 1) / 2;
    int actualSum = 0;
    for (int num : nums) {
        actualSum += num;
    }
    return expectedSum - actualSum;
}
```

### Power of Two
```cpp
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}
```

### Single Number II (Element Appears Once, Others Three Times)
```cpp
int singleNumber(std::vector<int>& nums) {
    // Count bits at each position mod 3
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int bitSum = 0;
        for (int num : nums) {
            bitSum += (num >> i) & 1;
        }
        result |= (bitSum % 3) << i;
    }
    return result;
}
```

### Single Number III (Two Unique Numbers)
```cpp
std::vector<int> singleNumber(std::vector<int>& nums) {
    // XOR all → get a XOR b
    int xorAB = 0;
    for (int num : nums) {
        xorAB ^= num;
    }

    // Find any set bit (a and b differ here)
    int diffBit = xorAB & (-xorAB);  // Lowest set bit

    // Partition by this bit
    int a = 0, b = 0;
    for (int num : nums) {
        if (num & diffBit) {
            a ^= num;
        } else {
            b ^= num;
        }
    }

    return {a, b};
}
```

---

## Common Bit Manipulation Tricks

### Checking and Setting Bits
```cpp
// Check if bit i is set
bool isSet = (x >> i) & 1;

// Set bit i
x |= (1 << i);

// Clear bit i
x &= ~(1 << i);

// Toggle bit i
x ^= (1 << i);
```

### Useful Patterns
```cpp
// Check if power of 2
bool isPow2 = (x & (x - 1)) == 0 && x > 0;

// Count trailing zeros
int tz = __builtin_ctz(x);

// Round up to next power of 2
int nextPow2(int n) {
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}

// Swap without temp
a ^= b;
b ^= a;
a ^= b;
```

### Bit Set Representation
```cpp
// Represent a set of small integers (0 to 31) as bits
int set = 0;
set |= (1 << 5);   // Add 5 to set
set &= ~(1 << 5);  // Remove 5 from set
bool has5 = set & (1 << 5);  // Check if 5 in set

// Iterate over all subsets of set
for (int subset = set; subset > 0; subset = (subset - 1) & set) {
    // process subset
}
```

---

## Common Mistakes

1. **Integer overflow with shifts**
   ```cpp
   // Wrong: 1 is int, shifting 31 might overflow
   1 << 31

   // Right: use long or unsigned
   1L << 31
   1u << 31
   ```

2. **Signed right shift**
   ```cpp
   // Signed integers: >> is arithmetic (sign-extends)
   // Unsigned integers: >> is logical (zero-fills)
   // For bit manipulation, prefer unsigned
   ```

3. **Precedence issues**
   ```cpp
   // Wrong: & has lower precedence than ==
   if (x & 1 == 1)  // Parsed as: x & (1 == 1)

   // Right: use parentheses
   if ((x & 1) == 1)
   ```

4. **Forgetting n > 0 check for power of 2**
   ```cpp
   // 0 & (0-1) = 0, but 0 is not a power of 2
   return n > 0 && (n & (n - 1)) == 0;
   ```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| XOR all elements | O(n) | O(1) |
| Count bits | O(k) where k = set bits | O(1) |
| Reverse bits | O(32) = O(1) | O(1) |
| Bit manipulation | O(1) | O(1) |

---

## When to Think "Bits"

| Scenario | Bit Technique |
|----------|---------------|
| Find unique among duplicates | XOR |
| Count something | Popcount |
| Check power of 2 | n & (n-1) |
| No extra space | Bit manipulation |
| Set operations on small integers | Bitmask |
| Toggle/flip | XOR with 1 |
| Multiply/divide by 2 | Shift |

---

## Interview Tips

1. **Know XOR properties**: Self-cancellation is key
2. **Mention built-ins**: Show you know `__builtin_popcount`
3. **Watch for overflow**: Use unsigned or long for shifts
4. **Verify with small examples**: Trace through 4-bit numbers
5. **Explain binary representation**: Show you understand bit layout

---

## Problems in This Category

| # | Problem | Key Technique |
|---|---------|---------------|
| 57 | Single Number | XOR all elements |
| 58 | Number of 1 Bits | Count set bits |
| 59 | Reverse Bits | Bit-by-bit or divide-conquer |
| 60 | Missing Number | XOR or sum formula |
