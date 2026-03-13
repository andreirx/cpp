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

When we push a new minimum, we store a negative difference. This signals that minVal changed and encodes the old minimum.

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
