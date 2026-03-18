# Patterns to Recognize - Shuffle an Array

## Pattern Category
**Fisher-Yates Shuffle** - Unbiased random permutation in O(n) time.

## Recognition Triggers

1. **"Random shuffle"** - Need uniform distribution
2. **"All permutations equally likely"** - Unbiased requirement
3. **"Random selection without replacement"** - Shuffle variant

## Mental Model

```
Fisher-Yates Algorithm:
For i from n-1 down to 1:
    j = random integer in [0, i]
    swap(arr[i], arr[j])

Why it works:
- Position n-1: picks from all n elements (each has 1/n chance)
- Position n-2: picks from remaining n-1 (each has 1/(n-1) chance)
- ...
- Total: n! permutations, each equally likely
```

## Algorithm Variants

| Variant | Direction | Swap Range |
|---------|-----------|------------|
| Original | i: n-1 → 1 | j ∈ [0, i] |
| Modern | i: 0 → n-2 | j ∈ [i, n-1] |
| Sattolo | i: n-1 → 1 | j ∈ [0, i-1] | (no fixed points)

## Common Mistakes

1. **Biased shuffle**: `j = rand() % n` for all positions
   - This is wrong! Some permutations more likely than others
2. **Wrong range**: `j ∈ [0, n)` instead of `[0, i]`
3. **Not saving original**: Need copy for reset

## Why Naive Approach is Wrong

```cpp
// WRONG - biased
for (int i = 0; i < n; ++i) {
    int j = rand() % n;  // Always pick from all n
    swap(arr[i], arr[j]);
}
```

This has n^n possible execution paths but only n! permutations.
n^n is not divisible by n! (usually), so some permutations are more likely.

## C++11 Specific Notes

```cpp
#include <random>
#include <algorithm>

// Good random number generation
std::random_device rd;
std::mt19937 gen(rd());

// Random in range [0, i]
std::uniform_int_distribution<> dist(0, i);
int j = dist(gen);

// Or use std::shuffle (does Fisher-Yates internally)
std::shuffle(arr.begin(), arr.end(), gen);
```

## Proof of Uniformity

For n elements, there are n! permutations.

Fisher-Yates has exactly n! execution paths:
- First iteration: n choices
- Second: n-1 choices
- ...
- Last: 1 choice
- Total: n × (n-1) × ... × 1 = n!

Each path leads to unique permutation, so each permutation has probability 1/n!.

## Related Problems

- Linked List Random Node (LC 382) - Reservoir sampling
- Random Pick Index (LC 398) - Weighted sampling
- Random Pick with Weight (LC 528)
