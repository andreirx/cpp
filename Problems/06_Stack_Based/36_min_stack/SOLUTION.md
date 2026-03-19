# Min Stack - Solution

## The Core Insight

Track minimums alongside regular elements. When we pop, we need to know what the minimum was before this element was pushed.

## Approach 1: Two Stacks

### Why Two Stacks?

- Main stack: regular stack operations
- Min stack: parallel stack tracking minimum at each level

### Algorithm

```
push(x):
  mainStack.push(x)
  if minStack.empty() or x <= minStack.top():
    minStack.push(x)

pop():
  if mainStack.top() == minStack.top():
    minStack.pop()
  mainStack.pop()

top():
  return mainStack.top()

getMin():
  return minStack.top()
```

### Walkthrough Example

```
push(-2): main=[-2], min=[-2]
push(0):  main=[-2,0], min=[-2]
push(-3): main=[-2,0,-3], min=[-2,-3]
getMin(): -3
pop():    main=[-2,0], min=[-2]
top():    0
getMin(): -2
```

### Complexity
- Time: O(1) for all operations
- Space: O(n) for two stacks

## Approach 2: Single Stack with Pairs

Store (value, current_min) pairs:

```cpp
stack<pair<int, int>> st;  // (value, min at this point)

void push(int x) {
    int newMin = st.empty() ? x : min(x, st.top().second);
    st.push({x, newMin});
}

void pop() { st.pop(); }
int top() { return st.top().first; }
int getMin() { return st.top().second; }
```

Same complexity, slightly different structure.

## Approach 3: Single Stack with Encoding (O(1) Extra Space)

### Clever Trick

Store modified values that encode both value and min information.

```cpp
long minVal;
stack<long> st;

void push(int x) {
    if (st.empty()) {
        st.push(0);
        minVal = x;
    } else {
        st.push((long)x - minVal);  // Difference from current min
        if (x < minVal) minVal = x;
    }
}

void pop() {
    long top = st.top(); st.pop();
    if (top < 0) {
        minVal = minVal - top;  // Restore previous min
    }
}

int top() {
    long top = st.top();
    return top < 0 ? minVal : minVal + top;
}

int getMin() { return minVal; }
```

### Why the Difference Encoding Works

The stack stores `diff = x - minVal` (the difference between the pushed value
and the current minimum at push time). This single value encodes two things:
whether `x` became a new minimum, and if so, what the old minimum was.

**Case 1: `x >= minVal` (not a new minimum).** Stored diff = `x - minVal >= 0`.
The minimum is unchanged.

- `top()`: diff >= 0, return `minVal + diff = minVal + (x - minVal) = x`.
  Correct.
- `pop()`: diff >= 0, `minVal` unchanged. Correct — the minimum before this
  push was the same `minVal`.

**Case 2: `x < minVal` (new minimum).** Let `oldMin = minVal` before push.
Stored diff = `x - oldMin < 0`. Then we update `minVal = x`.

- `top()`: diff < 0, return `minVal = x`. Correct — the actual value pushed
  was `x`, which is now the minimum.
- `pop()`: diff < 0, restore `minVal = minVal - diff = x - (x - oldMin) =
  oldMin`. Correct — removes the effect of this push on the minimum.

**The invariant at each stack level:** If the stored value is negative, then
`minVal` equals the actual pushed value, and `minVal - stored_value` recovers
the minimum that existed before this push. If the stored value is non-negative,
`minVal` is unchanged and `minVal + stored_value` recovers the actual value.

**Worked example:**

```
push(5):  empty, store 0, minVal=5        stack: [0]
push(3):  diff = 3-5 = -2, minVal=3       stack: [0, -2]
push(7):  diff = 7-3 = 4, minVal=3        stack: [0, -2, 4]
push(1):  diff = 1-3 = -2, minVal=1       stack: [0, -2, 4, -2]

top():  top=-2 < 0 → return minVal = 1    (correct: actual value is 1)
pop():  top=-2 < 0 → minVal = 1-(-2) = 3  stack: [0, -2, 4]
        (restored min to 3, before 1 was pushed)
top():  top=4 >= 0 → return 3+4 = 7       (correct: actual value is 7)
pop():  top=4 >= 0 → minVal stays 3       stack: [0, -2]
getMin(): 3                                (correct)
pop():  top=-2 < 0 → minVal = 3-(-2) = 5  stack: [0]
        (restored min to 5, before 3 was pushed)
```

**Why `long` instead of `int`:** The difference `x - minVal` can overflow a
32-bit integer. If `x = -2,147,483,648` (INT_MIN) and `minVal = 1`, the
difference is `-2,147,483,649`, which exceeds int range. Using `long` (64-bit)
prevents undefined behavior. This is the same class of signed-overflow hazard
as the midpoint calculation in binary search (see problem 41).

### Complexity
- Time: O(1)
- Space: O(1) extra (just minVal variable)

## Why Track Min at Each Level?

Consider: push 5, push 3, push 7
- Current min is 3
- Pop 7: min still 3
- Pop 3: min should be 5, but how do we know?

Without tracking, popping the minimum loses information about previous minimums.

## Edge Cases

1. **Pop the minimum**: Must restore previous minimum
2. **Duplicate minimums**: push(1), push(1), pop() → min still 1
3. **All same values**: Every element is the minimum

## C++ Implementation (Two Stacks)

```cpp
class MinStack {
    stack<int> mainStack;
    stack<int> minStack;

public:
    void push(int val) {
        mainStack.push(val);
        if (minStack.empty() || val <= minStack.top()) {
            minStack.push(val);
        }
    }

    void pop() {
        if (mainStack.top() == minStack.top()) {
            minStack.pop();
        }
        mainStack.pop();
    }

    int top() {
        return mainStack.top();
    }

    int getMin() {
        return minStack.top();
    }
};
```

## Why <= Not < for MinStack Push?

```cpp
if (val <= minStack.top())  // Must be <=, not <
```

Consider: push(1), push(1)
- If we use <, second 1 not pushed to minStack
- pop() removes 1 from minStack
- Now minStack is wrong!

With <=, both 1s are in minStack, correct behavior preserved.
