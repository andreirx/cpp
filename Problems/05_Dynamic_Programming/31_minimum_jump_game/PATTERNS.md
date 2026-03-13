# Patterns to Recognize - Minimum Jump Game

## Pattern Category
**Greedy BFS / Range Tracking**

## Recognition Triggers

1. **"Minimum jumps"** - Optimization, think BFS
2. **"Each element represents max jump"** - Variable step size
3. **"Reach the end"** - Target last index

## Key Insight: BFS Without Queue

Think of it as BFS levels:
- Level 0: Start position
- Level 1: All positions reachable in 1 jump
- Level 2: All positions reachable in 2 jumps
- ...

Track the "frontier" of each level.

## The Template

```cpp
int jump(vector<int>& nums) {
    int n = nums.size();
    if (n <= 1) return 0;

    int jumps = 0;
    int currentEnd = 0;   // End of current jump range
    int farthest = 0;     // Farthest we can reach

    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);

        if (i == currentEnd) {
            jumps++;
            currentEnd = farthest;
            if (currentEnd >= n - 1) break;
        }
    }

    return jumps;
}
```

## Visual Example

```
nums = [2, 3, 1, 1, 4]
index:  0  1  2  3  4

Jump 1: From index 0, can reach indices 1, 2
        currentEnd = 2, farthest = 2

Jump 2: From indices 1-2, farthest reach is 4
        currentEnd = 4, reached end!

Answer: 2 jumps
```

## Time & Space Complexity

- Time: O(n) - single pass
- Space: O(1) - few variables

## Why Greedy Works

At each "level", we know the farthest we can reach.
Jumping to the farthest point from current level is always optimal
(or at least as good as any other choice).

## Common Mistakes

1. **Loop until n, not n-1**: We don't need to "jump from" last position
2. **Not handling n=1**: Already at end, 0 jumps
3. **Confusing with "can reach" problem**: That's just check if reachable

## Related Problem: Jump Game I

Just check if reachable (not minimum jumps):
```cpp
bool canJump(vector<int>& nums) {
    int farthest = 0;
    for (int i = 0; i <= farthest && i < n; i++) {
        farthest = max(farthest, i + nums[i]);
    }
    return farthest >= n - 1;
}
```

## Interview Discussion Points

1. **Common interview question**
   - High priority problem
   - Greedy solution preferred over DP
   - Know the level-based BFS intuition

2. **Why greedy, not DP?**
   - DP is O(n²) - check all positions
   - Greedy is O(n) - track farthest reach
   - Greedy works because we always extend maximally

3. **BFS intuition?**
   - Level 0: start
   - Level 1: positions reachable in 1 jump
   - Level 2: positions reachable in 2 jumps
   - Answer = level when we reach end

4. **Difference from Jump Game I?**
   - JG1: Can we reach end? (just check farthest >= n-1)
   - JG2: Minimum jumps to reach end? (count levels)

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::max

int jump(std::vector<int>& nums) {
    int n = nums.size();
    if (n <= 1) return 0;

    int jumps = 0;
    int currentEnd = 0;   // End of current BFS level
    int farthest = 0;     // Farthest reachable position

    for (int i = 0; i < n - 1; ++i) {
        farthest = std::max(farthest, i + nums[i]);

        if (i == currentEnd) {
            jumps++;
            currentEnd = farthest;
            if (currentEnd >= n - 1) break;  // Early termination
        }
    }
    return jumps;
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Max** | `std::max` | Update farthest reach |
| **Container** | `std::vector<int>` | Input array |
| **Variables** | `int` | Track state in O(1) space |

**Greedy insight:** This is BFS without a queue - track level boundaries with variables.

## Related Problems

- Jump Game I (can reach?)
- Jump Game III (can reach zero?)
- Jump Game VII (with constraints)
