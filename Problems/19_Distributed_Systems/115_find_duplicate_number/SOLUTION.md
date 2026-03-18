# Find the Duplicate Number - Solution

## The Core Insight

Treat the array as a linked list:
- Index i has an edge to index nums[i]
- Since values are in [1,n], all edges are valid
- A duplicate value means two indices point to the same node = cycle!

The duplicate number is the entry point of the cycle.

## Approach: Floyd's Cycle Detection

### Phase 1: Find Intersection

Move slow pointer one step, fast pointer two steps until they meet.

```cpp
int slow = nums[0];
int fast = nums[0];
do {
    slow = nums[slow];
    fast = nums[nums[fast]];
} while (slow != fast);
```

### Phase 2: Find Cycle Entry

Reset slow to start, move both one step until they meet again.

```cpp
slow = nums[0];
while (slow != fast) {
    slow = nums[slow];
    fast = nums[fast];
}
return slow;  // This is the duplicate
```

## Why Phase 2 Works

Let's say:
- Distance from start to cycle entry = μ
- Cycle length = λ
- When they first meet, slow has traveled μ + k₁ steps for some k₁

At meeting point:
- Slow is at position (μ + k₁) from start
- This position is (k₁ - (λ - μ)) = (k₁ + μ - λ) steps into the cycle

Key insight: The meeting point is λ - μ steps **before** the cycle entry.

In Phase 2:
- Slow starts at beginning, travels μ steps to reach entry
- Fast starts at meeting point, travels μ steps
- Fast: meeting point + μ steps = cycle entry (wrapping around)

So they meet at the cycle entry = the duplicate number!

## Walkthrough

```
nums = [1, 3, 4, 2, 2]
       0  1  2  3  4

Implicit graph:
0 → 1 → 3 → 2 → 4 → 2 (cycle)
            ↑_______↓

Phase 1:
slow: 0 → 1 → 3 → 2 → 4 → 2
fast: 0 → 3 → 4 → 4 → 4 → 4

Wait, let me trace more carefully:
slow = nums[0] = 1
fast = nums[0] = 1

Iteration 1:
  slow = nums[1] = 3
  fast = nums[nums[1]] = nums[3] = 2

Iteration 2:
  slow = nums[3] = 2
  fast = nums[nums[2]] = nums[4] = 2

slow == fast == 2 (meet!)

Phase 2:
slow = nums[0] = 1
fast = 2

Iteration 1:
  slow = nums[1] = 3
  fast = nums[2] = 4

Iteration 2:
  slow = nums[3] = 2
  fast = nums[4] = 2

slow == fast == 2

Answer: 2
```

## Complexity Analysis

**Time:** O(n)
- Phase 1: At most O(n) iterations
- Phase 2: At most O(n) iterations

**Space:** O(1) - only two pointers

## Alternative: Binary Search on Values

Count how many numbers are ≤ mid. If count > mid, duplicate is in [1, mid].

```cpp
int low = 1, high = n;
while (low < high) {
    int mid = low + (high - low) / 2;
    int count = count_if(nums.begin(), nums.end(),
                         [mid](int x) { return x <= mid; });
    if (count > mid) high = mid;
    else low = mid + 1;
}
return low;
```

Time: O(n log n), Space: O(1)

Floyd's is better at O(n).
