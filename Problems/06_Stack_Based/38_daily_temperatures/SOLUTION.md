# Daily Temperatures - Solution

## The Core Insight

For each day, we need the **next warmer day**. This is the classic **monotonic decreasing stack** pattern - maintain a stack of indices where temperatures are decreasing.

## Why Monotonic Stack?

When we see a warmer temperature, it's the answer for all cooler days still waiting in the stack.

## Approach: Monotonic Decreasing Stack

### Algorithm Steps

```
1. result[n] = all zeros
2. stack = empty (stores indices)
3. For each day i:
   a. While stack not empty AND temps[i] > temps[stack.top()]:
      - j = stack.pop()
      - result[j] = i - j  // Found warmer day for j
   b. Push i to stack
4. Return result
```

### Walkthrough Example

```
temps = [73, 74, 75, 71, 69, 72, 76, 73]

i=0, temp=73: stack=[], push 0 → stack=[0]
i=1, temp=74: 74 > temps[0]=73
              pop 0, result[0]=1-0=1
              push 1 → stack=[1]
i=2, temp=75: 75 > temps[1]=74
              pop 1, result[1]=2-1=1
              push 2 → stack=[2]
i=3, temp=71: 71 < temps[2]=75
              push 3 → stack=[2,3]
i=4, temp=69: 69 < temps[3]=71
              push 4 → stack=[2,3,4]
i=5, temp=72: 72 > temps[4]=69
              pop 4, result[4]=5-4=1
              72 > temps[3]=71
              pop 3, result[3]=5-3=2
              72 < temps[2]=75
              push 5 → stack=[2,5]
i=6, temp=76: 76 > temps[5]=72
              pop 5, result[5]=6-5=1
              76 > temps[2]=75
              pop 2, result[2]=6-2=4
              push 6 → stack=[6]
i=7, temp=73: 73 < temps[6]=76
              push 7 → stack=[6,7]

result = [1, 1, 4, 2, 1, 1, 0, 0]
```

## Complexity Analysis

**Time: O(n)**
- Each index pushed once, popped at most once

**Space: O(n)**
- Stack can hold all indices in worst case (decreasing temps)

## Why "Monotonic Decreasing"?

The stack always maintains decreasing temperatures (from bottom to top):
- We only push when current is cooler than top
- We pop all warmer elements before pushing

This ensures when we pop, the current day IS the next warmer day.

## C++ Implementation

```cpp
vector<int> dailyTemperatures(vector<int>& temps) {
    int n = temps.size();
    vector<int> result(n, 0);
    stack<int> st;  // Indices of decreasing temps

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temps[i] > temps[st.top()]) {
            int j = st.top(); st.pop();
            result[j] = i - j;
        }
        st.push(i);
    }

    return result;
}
```

## Edge Cases

1. **Always decreasing**: [76,75,74,73] → [0,0,0,0] (no warmer days)
2. **Always increasing**: [70,71,72,73] → [1,1,1,0]
3. **All same**: [70,70,70,70] → [0,0,0,0]
4. **Single element**: [70] → [0]

## Pattern Recognition

"Next greater element" problems use monotonic stack:

| Problem | Stack Type | Direction |
|---------|------------|-----------|
| Next Greater Element | Decreasing | Forward |
| Previous Greater Element | Decreasing | Backward |
| Next Smaller Element | Increasing | Forward |
| Previous Smaller Element | Increasing | Backward |

## Alternative: Backward Pass

Can also iterate backward:

```cpp
for (int i = n - 1; i >= 0; i--) {
    while (!st.empty() && temps[st.top()] <= temps[i]) {
        st.pop();
    }
    result[i] = st.empty() ? 0 : st.top() - i;
    st.push(i);
}
```

Same complexity, different intuition.
