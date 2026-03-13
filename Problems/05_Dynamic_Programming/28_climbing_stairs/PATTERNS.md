# Patterns to Recognize - Climbing Stairs

## Pattern Category
**Linear DP / Fibonacci Pattern**

## Recognition Triggers

1. **"How many ways"** - Counting problem → DP
2. **"1 or 2 steps"** - Binary choice at each step
3. **"Reach the top"** - Target state

## Key Insight

To reach step n:
- Come from step n-1 (one step)
- Come from step n-2 (two steps)

`dp[n] = dp[n-1] + dp[n-2]` — This is Fibonacci!

## The Template

```cpp
int climbStairs(int n) {
    if (n <= 2) return n;

    int prev2 = 1;  // dp[1]
    int prev1 = 2;  // dp[2]

    for (int i = 3; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}
```

## Space Optimization

| Approach | Space |
|----------|-------|
| Array dp[n] | O(n) |
| Two variables | O(1) |
| Matrix exponentiation | O(1) but O(log n) time |

## Time & Space Complexity

- Time: O(n)
- Space: O(1) with optimization

## Generalization: K Steps

If can take 1, 2, ..., k steps:
```cpp
dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-k]
```

Use sliding window sum for O(n) time.

## Common Mistakes

1. **Base cases**: dp[1]=1, dp[2]=2 (not dp[0]=1, dp[1]=1)
2. **Off-by-one**: n stairs means reaching step n
3. **Integer overflow**: For large n, need modulo

## Mathematical Formula

Actually Fibonacci: `F(n+1)` where F is Fibonacci sequence.

Closed form: `F(n) = (φ^n - ψ^n) / √5`
Where φ = (1+√5)/2, ψ = (1-√5)/2

## Interview Discussion Points

1. **Why is this Fibonacci?**
   - dp[n] = dp[n-1] + dp[n-2]
   - Exactly Fibonacci recurrence
   - Show you recognize the pattern

2. **Space optimization?**
   - Full array O(n) → two variables O(1)
   - Classic DP space reduction technique
   - The Deep Dive mentions this pattern

3. **Can we do better than O(n)?**
   - Matrix exponentiation: O(log n)
   - Fibonacci closed form: O(1) but floating point issues
   - For interviews, O(n) is usually expected

4. **What if steps are 1, 2, or 3?**
   - dp[n] = dp[n-1] + dp[n-2] + dp[n-3]
   - Use sliding window of 3 variables

## C++11 Specific Notes

```cpp
// Space-optimized Fibonacci pattern
int climbStairs(int n) {
    if (n <= 2) return n;

    int prev2 = 1;  // dp[n-2]
    int prev1 = 2;  // dp[n-1]

    for (int i = 3; i <= n; ++i) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// Note: For large n, might overflow int
// Use long long or modulo arithmetic
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **State Variables** | `int prev1, prev2` | O(1) space |
| **Full Table** | `std::vector<int>` | If needed for debugging |
| **Large n** | `long long` | Prevent overflow |

**From Deep Dive:** This is the simplest DP space optimization - reducing O(n) to O(1) by observing that only previous two states are needed.

## Related Problems

- Min Cost Climbing Stairs
- House Robber (similar recurrence)
- Decode Ways
- Unique Paths
