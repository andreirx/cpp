# Subsets - Solution

## The Core Insight

Generating all subsets = making n independent binary decisions:
- For nums[0]: include or exclude?
- For nums[1]: include or exclude?
- ...
- For nums[n-1]: include or exclude?

Total combinations: 2 * 2 * ... * 2 = 2^n

## Approach 1: Backtracking (Include/Exclude)

### Why It Works

We process elements left-to-right. At each recursion level:
1. Record current subset (it's valid!)
2. Try adding each remaining element
3. Recurse with that element
4. Remove it (backtrack)

The `start` parameter ensures we only consider elements after the current index, preventing duplicate subsets like {2,1} when {1,2} exists.

### Algorithm

```
backtrack(start, current):
    Record current as valid subset

    FOR i = start to n-1:
        current.append(nums[i])
        backtrack(i + 1, current)   # Note: i+1, not start+1
        current.pop()
```

### Walkthrough

```
nums = [1, 2, 3]

backtrack(0, [])
├── Record []
├── i=0: add 1 → backtrack(1, [1])
│   ├── Record [1]
│   ├── i=1: add 2 → backtrack(2, [1,2])
│   │   ├── Record [1,2]
│   │   └── i=2: add 3 → backtrack(3, [1,2,3])
│   │       └── Record [1,2,3]
│   └── i=2: add 3 → backtrack(3, [1,3])
│       └── Record [1,3]
├── i=1: add 2 → backtrack(2, [2])
│   ├── Record [2]
│   └── i=2: add 3 → backtrack(3, [2,3])
│       └── Record [2,3]
└── i=2: add 3 → backtrack(3, [3])
    └── Record [3]

Result: [[], [1], [1,2], [1,2,3], [1,3], [2], [2,3], [3]]
```

## Approach 2: Iterative (Cascading)

### Why It Works

Start with empty set. For each element, create new subsets by copying all existing subsets and adding the element.

```
Start: [[]]
Add 1: [[], [1]]
Add 2: [[], [1], [2], [1,2]]
Add 3: [[], [1], [2], [1,2], [3], [1,3], [2,3], [1,2,3]]
```

### Algorithm

```
result = [[]]
FOR each num in nums:
    new_subsets = []
    FOR each subset in result:
        new_subsets.append(subset + [num])
    result.extend(new_subsets)
```

## Approach 3: Bit Manipulation

### Why It Works: The Subset-Binary Bijection

Each subset of an n-element set corresponds to exactly one n-bit binary number. This is a
**bijection** (one-to-one and onto mapping):

- For each element nums[i], there are exactly two states: included (1) or excluded (0)
- An n-element set has n independent binary decisions
- An n-bit binary number encodes exactly n independent binary decisions
- Therefore: subsets of {nums[0], ..., nums[n-1]} ↔ integers in [0, 2^n - 1]

The mapping is:
- Bit i = 1 means nums[i] is included
- Bit i = 0 means nums[i] is excluded

**Why this is a bijection (not just a mapping):**
- **Injective (no collisions):** Two different subsets differ in at least one element, so
  their bitmasks differ in at least one bit, producing different integers.
- **Surjective (nothing missed):** Every n-bit integer corresponds to some subset — read
  each bit to decide which elements to include.

This is the same principle behind the mathematical identity |P(S)| = 2^|S| (the power set
of an n-element set has 2^n elements).

For n=3:
```
000 (0) → []
001 (1) → [1]
010 (2) → [2]
011 (3) → [1,2]
100 (4) → [3]
101 (5) → [1,3]
110 (6) → [2,3]
111 (7) → [1,2,3]
```

### Algorithm

```
FOR mask = 0 to 2^n - 1:
    subset = []
    FOR i = 0 to n-1:
        IF mask has bit i set:
            subset.append(nums[i])
    result.append(subset)
```

## Complexity Analysis

All approaches:
- **Time: O(n * 2^n)** - 2^n subsets, O(n) to copy each
- **Space: O(n)** - Current subset (recursion/iteration state)

## Comparison

| Approach | Pros | Cons |
|----------|------|------|
| Backtracking | Natural for adding constraints | Recursion overhead |
| Iterative | No recursion | Copies subsets repeatedly |
| Bit Manipulation | Elegant, no recursion | Limited to n <= 30-ish |

## Edge Cases

1. **Single element**: `[1]` → `[[], [1]]`
2. **Empty input**: `[]` → `[[]]` (just empty set)
3. **Negative numbers**: Work identically
