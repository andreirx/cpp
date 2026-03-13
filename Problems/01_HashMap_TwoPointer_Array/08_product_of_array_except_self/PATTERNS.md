# Patterns to Recognize - Product of Array Except Self

## Pattern Category
**Prefix/Suffix Computation** - Precompute running results from both directions

## Recognition Triggers

1. **"Except self"** - Need contribution from left AND right, excluding current
2. **"No division"** - Can't just compute total and divide
3. **"O(n) time"** - Single or double pass, no nested loops

## Mental Model

```
For nums = [1, 2, 3, 4]:

Left products:  [1, 1, 2, 6]     (product of everything to the left)
Right products: [24, 12, 4, 1]  (product of everything to the right)

answer[i] = left[i] * right[i]
answer = [1*24, 1*12, 2*4, 6*1] = [24, 12, 8, 6]
```

## Why No Division?

1. **Zeros cause problems**: Can't divide by zero
2. **Integer overflow**: Might overflow before dividing
3. **This tests prefix/suffix thinking**, not math tricks

## Approaches

| Method | Time | Space |
|--------|------|-------|
| Division (forbidden) | O(n) | O(1) |
| Two arrays (prefix/suffix) | O(n) | O(n) |
| One array + variable | O(n) | O(1)* |

*Excluding output array

## Space Optimization

Instead of two arrays:
1. Build left products into output array
2. Traverse right-to-left with a running suffix product
3. Multiply in-place

```cpp
// First pass: left products into answer
answer[0] = 1;
for (int i = 1; i < n; i++) {
    answer[i] = answer[i-1] * nums[i-1];
}

// Second pass: multiply by right products
int right = 1;
for (int i = n-1; i >= 0; i--) {
    answer[i] *= right;
    right *= nums[i];
}
```

## Handling Zeros

The prefix/suffix approach naturally handles zeros:
- If there's one zero, only that position gets non-zero result
- If there are two+ zeros, all results are zero

## Related Problems

- Running Sum of 1D Array (simpler prefix)
- Maximum Product Subarray
- Subarray Product Less Than K

## C++11 Notes

```cpp
// Reserve space to avoid reallocations
std::vector<int> answer(n, 1);

// Avoid integer overflow with long long if needed
// (Not needed here due to constraints, but good to mention)
```
