# Single Number - Solution

## The Core Insight

XOR all numbers: pairs cancel, single remains. This relies on three properties
of XOR that follow directly from its definition.

### What is XOR?

XOR (exclusive or) operates on each bit position independently. For two input bits:

```
A  B  A^B
0  0   0
0  1   1
1  0   1
1  1   0
```

Output is 1 if and only if the inputs differ. For multi-bit integers, XOR applies
this truth table to each bit position in parallel:

```
  0110 1010   (106)
^ 1100 0011   (195)
= 1010 1001   (169)
```

At the hardware level, XOR is a single logic gate (2 transistors in CMOS). On x86,
the `xor` instruction processes 32 or 64 bits in one clock cycle. `xor eax, eax` is
the standard idiom to zero a register — faster than `mov eax, 0` because the CPU
recognizes it as a zeroing idiom and eliminates the dependency on the old value.

### Why the Properties Hold

All three properties follow directly from the truth table:

**Self-inverse (`a ^ a = 0`):** Every bit of `a` compared with itself — same inputs
→ output is 0 (row 1 or row 4 of the truth table). Every bit becomes 0.

**Identity (`a ^ 0 = a`):** XOR with 0 never flips: `0^0=0`, `1^0=1`. Every bit
of `a` is preserved.

**Commutative and associative:** Commutativity is visible in the truth table (swap
A and B columns, output unchanged). Associativity can be verified by exhaustive
check of all 8 combinations of 3 bits — both `(a^b)^c` and `a^(b^c)` produce 1
when an odd number of inputs are 1.

## Approach: XOR All Elements

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int num : nums) {
        result ^= num;
    }
    return result;
}
```

### Walkthrough Example

```
nums = [4, 1, 2, 1, 2]

result = 0
0 ^ 4 = 4
4 ^ 1 = 5
5 ^ 2 = 7
7 ^ 1 = 6  (1 cancels)
6 ^ 2 = 4  (2 cancels)

Result: 4 (the single number)
```

Binary view:
```
4 = 100
1 = 001
2 = 010
1 = 001
2 = 010
─────────
XOR= 100 = 4
```

## Complexity Analysis

**Time: O(n)** - single pass

**Space: O(1)** - one variable

## Why XOR Works

For any number appearing twice:
```
... ^ a ^ ... ^ a ^ ... = ... ^ (a ^ a) ^ ... = ... ^ 0 ^ ... = ...
```

The pairs cancel out, leaving only the single number.

## Edge Cases

1. **Single element array**: Return that element
2. **Negative numbers**: XOR works on bit representation, handles negatives correctly
3. **Zero in array**: Works (0 ^ x = x)

## Variants

### Two Single Numbers

If two numbers appear once, others twice:
1. XOR all → get a ^ b
2. Find any set bit (differing bit between a and b)
3. Partition numbers by that bit
4. XOR each partition separately

```cpp
vector<int> singleNumber(vector<int>& nums) {
    int xorAll = 0;
    for (int n : nums) xorAll ^= n;

    // Find rightmost set bit
    int diffBit = xorAll & (-xorAll);

    int a = 0, b = 0;
    for (int n : nums) {
        if (n & diffBit) a ^= n;
        else b ^= n;
    }
    return {a, b};
}
```

**Why `n & (-n)` isolates the lowest set bit:**

In two's complement, `-n = ~n + 1` (flip all bits, add 1). The addition propagates
a carry through all the trailing 1s of `~n` (which were trailing 0s of `n`):

```
n    = 01010100
~n   = 10101011       (flip all bits)
~n+1 = 10101100       (add 1: carry propagates through trailing 1s)
         this is -n

n & -n:
  01010100
& 10101100
= 00000100            (only the lowest set bit survives)
```

Everything above the lowest set bit: `n` and `-n` have opposite bits (due to the
flip), so AND gives 0. Everything below it: both are 0. At the lowest set bit
itself: both are 1.

**Why partitioning by this bit separates the two singles:** Since `xorAll = a ^ b`,
any set bit in `xorAll` represents a position where `a` and `b` differ. Partitioning
all numbers by that bit puts `a` in one group and `b` in the other. Paired numbers
go into the same group (both copies have the same bit value), so XOR within each
group cancels pairs and isolates the single.

### Single Number III (Appears Once, Others Three Times)

Count bits: each bit position sums to multiple of 3 (from triples) plus 0 or 1 (from single).

```cpp
int singleNumber(vector<int>& nums) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int bitSum = 0;
        for (int n : nums) {
            bitSum += (n >> i) & 1;
        }
        result |= (bitSum % 3) << i;
    }
    return result;
}
```

## Why Not HashMap?

HashMap works (count frequencies) but uses O(n) space.
XOR achieves O(1) space - elegant mathematical solution.

## XOR Properties Summary

| Property | Example |
|----------|---------|
| Self-inverse | a ^ a = 0 |
| Identity | a ^ 0 = a |
| Commutative | a ^ b = b ^ a |
| Associative | (a ^ b) ^ c = a ^ (b ^ c) |
