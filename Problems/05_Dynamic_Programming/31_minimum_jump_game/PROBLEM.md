# Jump Game II (Minimum Jumps)

**Difficulty:** Medium
**Frequency:** High
**Category:** DP, Greedy

## Problem Statement
Given an array where each element is max jump length from that position, return minimum number of jumps to reach the last index.

## Key Insight
Greedy: Track farthest reachable at each step.

```cpp
int jump(vector<int>& nums) {
    int jumps = 0;
    int currentEnd = 0;  // End of current jump range
    int farthest = 0;    // Farthest reachable

    for (int i = 0; i < nums.size() - 1; i++) {
        farthest = max(farthest, i + nums[i]);

        if (i == currentEnd) {  // Must jump
            jumps++;
            currentEnd = farthest;
        }
    }
    return jumps;
}
```

Common question: "minimum jumps to reach end of array"
