# Jump Game / Minimum Jumps - Solution

## Problem Variants

### Jump Game I: Can you reach the end?
### Jump Game II: Minimum jumps to reach the end?

## Jump Game I: Can Reach?

### Core Insight

Track the **farthest reachable index**. If at any point current index > farthest, we're stuck.

### Greedy Approach

```cpp
bool canJump(vector<int>& nums) {
    int farthest = 0;

    for (int i = 0; i < nums.size(); i++) {
        if (i > farthest) return false;  // Can't reach index i
        farthest = max(farthest, i + nums[i]);
        if (farthest >= nums.size() - 1) return true;
    }

    return true;
}
```

**Time: O(n)**, **Space: O(1)**

### Walkthrough

```
nums = [2, 3, 1, 1, 4]

i=0: farthest = max(0, 0+2) = 2
i=1: farthest = max(2, 1+3) = 4 ≥ 4 → return true
```

```
nums = [3, 2, 1, 0, 4]

i=0: farthest = 3
i=1: farthest = 3
i=2: farthest = 3
i=3: farthest = 3
i=4: 4 > 3 → return false (stuck at index 3)
```

## Jump Game II: Minimum Jumps

### Core Insight

Use **BFS-like levels**. Each level = positions reachable with k jumps. Count levels until we reach the end.

### Greedy BFS Approach

```cpp
int jump(vector<int>& nums) {
    if (nums.size() <= 1) return 0;

    int jumps = 0;
    int currentEnd = 0;    // End of current level
    int farthest = 0;      // Farthest we can reach from current level

    for (int i = 0; i < nums.size() - 1; i++) {
        farthest = max(farthest, i + nums[i]);

        if (i == currentEnd) {
            // Must jump now
            jumps++;
            currentEnd = farthest;

            if (currentEnd >= nums.size() - 1) break;
        }
    }

    return jumps;
}
```

**Time: O(n)**, **Space: O(1)**

### Walkthrough

```
nums = [2, 3, 1, 1, 4]

i=0: farthest=2, i==currentEnd(0) → jump! jumps=1, currentEnd=2
i=1: farthest=4
i=2: farthest=4, i==currentEnd(2) → jump! jumps=2, currentEnd=4 ≥ 4 → done

Answer: 2 jumps
```

### Visual Explanation

```
nums:  [2, 3, 1, 1, 4]
        ↑
        Start (jump 0)

Level 1 (1 jump): indices 1-2 reachable
        [2, 3, 1, 1, 4]
            ▔▔▔▔▔▔▔

Level 2 (2 jumps): indices 3-4 reachable
        [2, 3, 1, 1, 4]
                  ▔▔▔▔▔▔

Index 4 reached in 2 jumps.
```

## DP Approach (Slower but Clearer)

```cpp
int jump(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, INT_MAX);
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= nums[i] && i + j < n; j++) {
            dp[i + j] = min(dp[i + j], dp[i] + 1);
        }
    }

    return dp[n - 1];
}
```

**Time: O(n × max_jump)**, **Space: O(n)**

Greedy is preferred for O(n).

## Why Greedy Works for Minimum Jumps

At each level, we **must** jump before exceeding currentEnd. Among all positions in current level, we pick the one that takes us farthest. This minimizes jumps because:
1. Delaying the jump doesn't help (we have to jump anyway)
2. Jumping to farthest reachable maximizes next level's reach

## Edge Cases

1. **Single element**: Already at end, return 0
2. **Cannot reach**: Problem usually guarantees reachable
3. **First element is 0**: If n > 1, cannot proceed
4. **Large jumps**: May skip directly to end

## Complexity Comparison

| Approach | Jump Game I | Jump Game II |
|----------|-------------|--------------|
| Greedy | O(n), O(1) | O(n), O(1) |
| DP | O(n), O(1) | O(n²), O(n) |
| BFS | O(n), O(n) | O(n), O(n) |

Greedy is optimal for both.
