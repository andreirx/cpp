# Climbing Stairs - Solution

## The Core Insight

To reach step n, you either came from step n-1 (one step) or step n-2 (two steps). The number of ways is the **sum of ways to reach those steps**.

## Recurrence Relation

```
ways(n) = ways(n-1) + ways(n-2)
```

This is the **Fibonacci sequence**!

## Base Cases

```
ways(1) = 1  // Just take one step
ways(2) = 2  // [1,1] or [2]
```

## Approach 1: Top-Down DP (Memoization)

```cpp
unordered_map<int, int> memo;

int climbStairs(int n) {
    if (n <= 2) return n;
    if (memo.count(n)) return memo[n];
    memo[n] = climbStairs(n-1) + climbStairs(n-2);
    return memo[n];
}
```

**Time: O(n)**, **Space: O(n)**

## Approach 2: Bottom-Up DP (Tabulation)

```cpp
int climbStairs(int n) {
    if (n <= 2) return n;

    vector<int> dp(n + 1);
    dp[1] = 1;
    dp[2] = 2;

    for (int i = 3; i <= n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
    }

    return dp[n];
}
```

**Time: O(n)**, **Space: O(n)**

## Approach 3: Space Optimized

Only need previous two values:

```cpp
int climbStairs(int n) {
    if (n <= 2) return n;

    int prev2 = 1;  // ways(1)
    int prev1 = 2;  // ways(2)

    for (int i = 3; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}
```

**Time: O(n)**, **Space: O(1)**

## Walkthrough Example

```
n = 5

Step 1: 1 way [1]
Step 2: 2 ways [1,1], [2]
Step 3: 1+2 = 3 ways [1,1,1], [1,2], [2,1]
Step 4: 2+3 = 5 ways
Step 5: 3+5 = 8 ways

Answer: 8
```

## Why This is Fibonacci

```
Fib: 1, 1, 2, 3, 5, 8, 13, ...
     F(1) F(2) F(3) F(4) F(5) F(6) ...

Stairs: 1, 2, 3, 5, 8, 13, ...
        S(1) S(2) S(3) S(4) S(5) ...

S(n) = F(n+1)
```

The offset is because of different base cases, but the recurrence is identical.

## Approach 4: Matrix Exponentiation (O(log n))

For very large n, use matrix form of Fibonacci:

```
[F(n+1)]   [1 1]^n   [1]
[F(n)  ] = [1 0]   × [0]
```

Matrix exponentiation gives O(log n) time. Overkill for this problem but shows mathematical depth.

## Edge Cases

1. **n = 1**: Return 1
2. **n = 2**: Return 2
3. **n = 0**: Usually undefined (problem says n ≥ 1)

## Generalization: k Steps

If you can take 1 to k steps:

```
dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-k]
```

This becomes O(n×k) or O(n) with sliding window sum.

## Why DP Works Here

### Optimal Substructure
Best way to reach step n involves best ways to reach steps n-1 and n-2.

### Overlapping Subproblems
Without memoization, we'd recompute ways(3), ways(4), etc. multiple times.

```
         ways(5)
        /       \
    ways(4)    ways(3)
    /    \     /    \
ways(3) ways(2) ways(2) ways(1)
```

Memoization ensures each subproblem solved once.
