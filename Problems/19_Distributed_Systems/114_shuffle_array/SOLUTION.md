# Shuffle an Array - Solution

## The Core Insight

To get a uniformly random permutation, each permutation must be equally likely. Fisher-Yates achieves this by:
1. Selecting position n-1 randomly from all n elements
2. Selecting position n-2 randomly from remaining n-1 elements
3. And so on...

This creates exactly n! equally likely outcomes.

## Approach: Fisher-Yates Shuffle

### Algorithm

```cpp
void shuffle(vector<int>& arr) {
    int n = arr.size();
    for (int i = n - 1; i >= 1; --i) {
        // Pick random index j in [0, i]
        int j = rand() % (i + 1);
        swap(arr[i], arr[j]);
    }
}
```

**Modern variant** (iterate forward):
```cpp
void shuffle(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        // Pick random index j in [i, n-1]
        int j = i + rand() % (n - i);
        swap(arr[i], arr[j]);
    }
}
```

Both are equivalent and produce uniform distribution.

### Walkthrough

```
arr = [1, 2, 3, 4, 5]

i=4: j = random(0,4) = 2
     swap(arr[4], arr[2]) → [1, 2, 5, 4, 3]

i=3: j = random(0,3) = 0
     swap(arr[3], arr[0]) → [4, 2, 5, 1, 3]

i=2: j = random(0,2) = 2
     swap(arr[2], arr[2]) → [4, 2, 5, 1, 3]

i=1: j = random(0,1) = 0
     swap(arr[1], arr[0]) → [2, 4, 5, 1, 3]

Result: [2, 4, 5, 1, 3]
```

## Why It's Uniform

**Counting argument:**

Number of execution paths = n × (n-1) × ... × 1 = n!

Each path produces exactly one permutation.

Therefore each permutation has probability 1/n!.

**Inductive argument:**

Base case: n=1 array has 1 permutation, 1 outcome. Done.

Inductive step: Assume true for n-1.
- First element can be any of n values (1/n each)
- Given first element, remaining is random permutation of n-1 (by induction)
- Total: n × (n-1)! = n! permutations, all equally likely.

## Complexity Analysis

**Time:** O(n) - single pass through array

**Space:** O(n) - store original for reset (the shuffle itself is in-place)

## Common Pitfall: Biased Shuffle

```cpp
// WRONG!
for (int i = 0; i < n; ++i) {
    int j = rand() % n;  // Always from [0, n)
    swap(arr[i], arr[j]);
}
```

This has n^n execution paths. For n=3:
- 27 paths for 6 permutations
- 27 % 6 ≠ 0, so some permutations more likely

## Reset Implementation

Keep copy of original array:
```cpp
class Solution {
    vector<int> original;
    vector<int> current;

public:
    Solution(vector<int>& nums) : original(nums), current(nums) {}

    vector<int> reset() {
        current = original;
        return current;
    }

    vector<int> shuffle() {
        // Fisher-Yates on current
        for (int i = current.size() - 1; i >= 1; --i) {
            int j = rand() % (i + 1);
            swap(current[i], current[j]);
        }
        return current;
    }
};
```
