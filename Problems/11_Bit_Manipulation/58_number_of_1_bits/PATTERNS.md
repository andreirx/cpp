# Patterns to Recognize - Number of 1 Bits

## Pattern Category
**Bit Counting (Hamming Weight)**

## Recognition Triggers

1. **"Count 1 bits"** - Hamming weight
2. **"Binary representation"** - Bit manipulation
3. **"O(1) or O(k)"** - k = number of 1 bits

## Two Approaches

### 1. Check Each Bit

```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        count += n & 1;  // Check LSB
        n >>= 1;         // Shift right
    }
    return count;
}
```

### 2. Brian Kernighan's Algorithm (Better)

```cpp
int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // Remove rightmost 1
        count++;
    }
    return count;
}
```

## Why `n & (n-1)` Works

```
n     = 1100
n-1   = 1011
n&n-1 = 1000  (rightmost 1 removed!)

n     = 1000
n-1   = 0111
n&n-1 = 0000  (rightmost 1 removed!)
```

Subtracting 1 flips all bits from rightmost 1 to end.
AND clears those bits.

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Check each bit | O(32) = O(1) | O(1) |
| Brian Kernighan | O(k) where k = # of 1s | O(1) |

## Visual Example

```
n = 11 (binary: 1011)

Step 1: 1011 & 1010 = 1010, count = 1
Step 2: 1010 & 1001 = 1000, count = 2
Step 3: 1000 & 0111 = 0000, count = 3

Answer: 3
```

## Common Mistakes

1. **Signed vs unsigned**: Use uint32_t to avoid sign bit issues
2. **Loop count**: With Brian Kernighan, loop count = 1s count

## Applications

- Hamming distance = XOR then count 1s
- Power of 2 check: `n & (n-1) == 0` and `n != 0`
- Count set bits in range

## Related Problems

- Reverse Bits
- Power of Two
- Counting Bits
- Hamming Distance
