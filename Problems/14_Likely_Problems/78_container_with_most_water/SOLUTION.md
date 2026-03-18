# Container With Most Water - Solution

## The Core Insight

Area between lines at positions i and j:
```
area(i, j) = (j - i) * min(height[i], height[j])
```

To maximize: want both large width AND large minimum height.

## Why the Two-Pointer Greedy is Correct (Formal Proof)

The two-pointer approach starts at maximum width (left=0, right=n-1) and moves the
shorter line inward. The claim: this never skips the optimal pair.

### The Elimination Argument

Suppose `height[left] < height[right]`. We claim: **no pair (left, j) with j < right can
beat the current pair (left, right).**

For any j with left < j < right:
```
area(left, j) = (j - left) * min(height[left], height[j])
```

Two cases:
- If height[j] >= height[left]: `min(height[left], height[j]) = height[left]`, and
  `j - left < right - left`. So area(left, j) < area(left, right).
- If height[j] < height[left]: `min(height[left], height[j]) < height[left]`, and
  width is also smaller. So area(left, j) < area(left, right).

In BOTH cases, every pair involving `left` with a narrower right boundary is strictly
worse than (left, right). So we can safely discard `left` and move to `left+1`.

Symmetric argument applies when `height[right] <= height[left]`.

### What This Proves

At each step, we eliminate exactly one line from consideration. The eliminated line
cannot participate in any pair better than the one we just computed. After n-1 steps,
we've considered enough to guarantee finding the optimal.

This is NOT "we always move toward the optimum." It's "we never skip the optimum." The
distinction matters: the algorithm may compute many suboptimal areas before finding the
best. It just guarantees the best isn't among the discarded pairs.

## Approach 1: Brute Force (For Understanding)

Check all pairs of lines.

```cpp
int maxArea(vector<int>& height) {
    int n = height.size();
    int maxArea = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int w = j - i;
            int h = min(height[i], height[j]);
            maxArea = max(maxArea, w * h);
        }
    }

    return maxArea;
}
```

**Time: O(n^2)**, Space: O(1)

## Approach 2: Two Pointers (Optimal)

Start with maximum width, greedily shrink by moving the shorter line.

```cpp
int maxArea(vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int maxArea = 0;

    while (left < right) {
        int w = right - left;
        int h = min(height[left], height[right]);
        maxArea = max(maxArea, w * h);

        // Move the shorter line
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return maxArea;
}
```

**Time: O(n)**, Space: O(1)

## Why Greedy Works: Detailed Proof

### Claim
If `height[left] < height[right]`, then for any `j` with `left < j < right`:
```
area(left, j) <= area(left, right)
```

So we can safely skip all pairs `(left, j)` and move `left++`.

### Proof

For any `j` with `left < j < right`:
- Width: `j - left < right - left` (smaller width)
- Height: `min(height[left], height[j]) <= height[left]` (height[left] is still the bottleneck or smaller)

So: `area(left, j) = (j - left) * min(height[left], height[j])`
    `<= (right - left) * height[left]`
    `= area(left, right)`

Therefore, moving `left++` doesn't miss any better solution involving `left`.

### Symmetric Argument
If `height[right] <= height[left]`, we can skip all pairs `(i, right)` and move `right--`.

## Walkthrough

```
height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
index  =  0  1  2  3  4  5  6  7  8

Initial: left=0, right=8

Step 1:
  L=0 (h=1), R=8 (h=7)
  width=8, h=min(1,7)=1, area=8
  1 < 7, move L++
  maxArea = 8

Step 2:
  L=1 (h=8), R=8 (h=7)
  width=7, h=min(8,7)=7, area=49
  8 > 7, move R--
  maxArea = 49

Step 3:
  L=1 (h=8), R=7 (h=3)
  width=6, h=min(8,3)=3, area=18
  8 > 3, move R--
  maxArea = 49

Step 4:
  L=1 (h=8), R=6 (h=8)
  width=5, h=min(8,8)=8, area=40
  8 == 8, move either (let's move R--)
  maxArea = 49

Step 5:
  L=1 (h=8), R=5 (h=4)
  width=4, h=min(8,4)=4, area=16
  8 > 4, move R--
  maxArea = 49

Step 6:
  L=1 (h=8), R=4 (h=5)
  width=3, h=min(8,5)=5, area=15
  8 > 5, move R--
  maxArea = 49

Step 7:
  L=1 (h=8), R=3 (h=2)
  width=2, h=min(8,2)=2, area=4
  8 > 2, move R--
  maxArea = 49

Step 8:
  L=1 (h=8), R=2 (h=6)
  width=1, h=min(8,6)=6, area=6
  8 > 6, move R--
  maxArea = 49

Now L=1, R=1, loop ends.

Answer: 49
```

## Optimization: Skip Equal Heights

When moving, we can skip lines that are shorter or equal (they can't improve).

```cpp
int maxArea(vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int maxArea = 0;

    while (left < right) {
        int h = min(height[left], height[right]);
        maxArea = max(maxArea, (right - left) * h);

        // Skip all lines shorter than or equal to current
        if (height[left] < height[right]) {
            int curr = height[left];
            while (left < right && height[left] <= curr) left++;
        } else {
            int curr = height[right];
            while (left < right && height[right] <= curr) right--;
        }
    }

    return maxArea;
}
```

Still O(n) but with better constants in practice.

## Edge Cases

1. **Two elements**: Return min(h[0], h[1]) * 1
2. **All same height**: Any pair works, return (n-1) * height
3. **Monotonic increasing**: First and last is best
4. **Monotonic decreasing**: First and last is best
5. **Single tall line**: Pair with next tallest

## Interview Tips

1. **Start with brute force**: O(n^2) - "Check all pairs"
2. **Identify redundancy**: "Moving away from shorter line can't help"
3. **Propose two pointers**: Start from ends, move shorter
4. **Prove correctness**: Show we don't skip optimal pair
5. **Analyze complexity**: O(n) time, O(1) space

## Comparison Table

| Problem | Lines Used | Output | Technique |
|---------|------------|--------|-----------|
| Container With Most Water | 2 (best pair) | Single max area | Two pointers |
| Trapping Rain Water | All bars | Total trapped water | DP / Two pointers / Stack |
| Largest Rectangle in Histogram | All bars | Max rectangle | Stack |

## Why This Is Easier Than Trapping Rain Water

1. **Only two lines matter**: Don't care about interior
2. **Single answer**: Not summing over positions
3. **Direct formula**: area = width * min(heights)
4. **Simpler proof**: Greedy elimination is straightforward

If you can solve Trapping Rain Water, Container With Most Water should be easy.
