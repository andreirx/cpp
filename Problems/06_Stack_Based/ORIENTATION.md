# Stack-Based Problems

## Relevance

Stacks handle problems involving **nested structures**, **matching pairs**, and **"next greater/smaller" queries**. The LIFO property naturally models recursive thinking and backtracking.

**In practice**: Expression evaluation in After Effects, bracket matching in code editors, undo operations, and histogram analysis for image processing.

---

## C++ STL Tools

```cpp
#include <stack>           // Standard stack
#include <deque>           // Double-ended (for special cases)
#include <vector>          // Can simulate stack
#include <string>          // Expression parsing

// Standard stack operations
std::stack<int> st;
st.push(x);               // O(1)
st.pop();                 // O(1) - removes, doesn't return
int top = st.top();       // O(1) - access top
bool empty = st.empty();  // O(1)
int size = st.size();     // O(1)

// Stack of pairs (common pattern)
std::stack<std::pair<int, int>> st;  // {value, index} or {value, min}
```

---

## Detection Patterns

### Stack Problem Signals
| Signal | Example |
|--------|---------|
| "Matching/balanced brackets" | Valid Parentheses |
| "Next greater/smaller element" | Daily Temperatures |
| "Evaluate expression" | Reverse Polish Notation |
| "Nested structure" | HTML tag matching |
| "Most recent" | Undo operations |
| "Histogram/skyline" | Largest Rectangle |
| "Monotonic" relationship needed | Stock span |

### Keywords
- "parentheses", "brackets", "braces"
- "nested", "balanced", "matching"
- "next greater", "next smaller"
- "span", "range until"
- "evaluate", "postfix", "RPN"
- "histogram", "rectangle"

---

## How to Think About These Problems

### The Stack Mental Model

```
Stack = "Remember things in order, process most recent first"

Push: "I might need this later"
Pop:  "I found what I was waiting for" or "This is no longer relevant"
Top:  "What am I currently waiting for?"
```

### Matching Problems
```
For each opening bracket: PUSH
For each closing bracket:
  - Check if top MATCHES
  - If yes: POP (found the pair)
  - If no: INVALID

At end: stack should be EMPTY
```

### Monotonic Stack
```
Maintain a stack where elements are always in sorted order

INCREASING stack: elements increase from bottom to top
DECREASING stack: elements decrease from bottom to top

When new element violates order → POP until order restored
Popped elements have "found their answer" (the new element)
```

### Expression Evaluation
```
For each token:
  - Number: PUSH onto operand stack
  - Operator: POP operands, compute, PUSH result
```

---

## Solution Templates

### Valid Parentheses
```cpp
bool isValid(std::string& s) {
    std::stack<char> st;
    std::unordered_map<char, char> pairs = {
        {')', '('}, {']', '['}, {'}', '{'}
    };

    for (char c : s) {
        if (pairs.count(c)) {
            // Closing bracket
            if (st.empty() || st.top() != pairs[c]) {
                return false;
            }
            st.pop();
        } else {
            // Opening bracket
            st.push(c);
        }
    }

    return st.empty();
}
```

### Min Stack (Augmented Stack)
```cpp
class MinStack {
    std::stack<std::pair<int, int>> st;  // {value, min_so_far}

public:
    void push(int val) {
        int newMin = st.empty() ? val : std::min(val, st.top().second);
        st.push({val, newMin});
    }

    void pop() {
        st.pop();
    }

    int top() {
        return st.top().first;
    }

    int getMin() {
        return st.top().second;
    }
};
```

### Reverse Polish Notation (RPN) Evaluation
```cpp
int evalRPN(std::vector<std::string>& tokens) {
    std::stack<int> st;

    for (const std::string& token : tokens) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            if (token == "+") st.push(a + b);
            else if (token == "-") st.push(a - b);
            else if (token == "*") st.push(a * b);
            else if (token == "/") st.push(a / b);
        } else {
            st.push(std::stoi(token));
        }
    }

    return st.top();
}
```

### Daily Temperatures (Monotonic Decreasing Stack)
```cpp
std::vector<int> dailyTemperatures(std::vector<int>& temperatures) {
    int n = temperatures.size();
    std::vector<int> result(n, 0);
    std::stack<int> st;  // Stores indices

    for (int i = 0; i < n; i++) {
        // Pop all elements smaller than current
        while (!st.empty() && temperatures[st.top()] < temperatures[i]) {
            int prevIndex = st.top();
            st.pop();
            result[prevIndex] = i - prevIndex;
        }
        st.push(i);
    }

    return result;
}
```

### Largest Rectangle in Histogram
```cpp
int largestRectangleArea(std::vector<int>& heights) {
    std::stack<int> st;
    int maxArea = 0;
    int n = heights.size();

    for (int i = 0; i <= n; i++) {
        int h = (i == n) ? 0 : heights[i];  // Sentinel at end

        while (!st.empty() && heights[st.top()] > h) {
            int height = heights[st.top()];
            st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = std::max(maxArea, height * width);
        }
        st.push(i);
    }

    return maxArea;
}
```

### Next Greater Element
```cpp
std::vector<int> nextGreater(std::vector<int>& nums) {
    int n = nums.size();
    std::vector<int> result(n, -1);
    std::stack<int> st;  // Indices of elements waiting for next greater

    for (int i = 0; i < n; i++) {
        while (!st.empty() && nums[st.top()] < nums[i]) {
            result[st.top()] = nums[i];
            st.pop();
        }
        st.push(i);
    }

    return result;
}
```

### Stock Span (Days since price was higher)
```cpp
class StockSpanner {
    std::stack<std::pair<int, int>> st;  // {price, span}

public:
    int next(int price) {
        int span = 1;

        while (!st.empty() && st.top().first <= price) {
            span += st.top().second;
            st.pop();
        }

        st.push({price, span});
        return span;
    }
};
```

---

## Monotonic Stack Patterns

### Increasing Stack (for Next Smaller)
```cpp
// Elements in stack are in increasing order (bottom to top)
// Used when looking for NEXT SMALLER element

while (!st.empty() && nums[st.top()] > nums[i]) {
    // st.top()'s next smaller is nums[i]
    st.pop();
}
st.push(i);
```

### Decreasing Stack (for Next Greater)
```cpp
// Elements in stack are in decreasing order (bottom to top)
// Used when looking for NEXT GREATER element

while (!st.empty() && nums[st.top()] < nums[i]) {
    // st.top()'s next greater is nums[i]
    st.pop();
}
st.push(i);
```

### Bidirectional (for both Previous and Next)
```cpp
// For problems like Largest Rectangle:
// Need previous smaller AND next smaller

// Left to right: find previous smaller
// Right to left: find next smaller
// Or: single pass with careful width calculation
```

---

## Common Mistakes

1. **Empty stack check before accessing**
   ```cpp
   // Wrong: crashes if empty
   int x = st.top();

   // Right: check first
   if (!st.empty()) {
       int x = st.top();
   }
   ```

2. **Pop doesn't return value**
   ```cpp
   // Wrong: pop() returns void
   int x = st.pop();

   // Right: get value, then pop
   int x = st.top();
   st.pop();
   ```

3. **Forgetting elements left in stack**
   ```cpp
   // Elements remaining in stack never found their "next"
   // May need to handle with sentinel or post-processing
   while (!st.empty()) {
       result[st.top()] = -1;  // No next greater
       st.pop();
   }
   ```

4. **Wrong comparison for monotonic**
   ```cpp
   // For next GREATER: pop when st.top() < current (strictly less)
   // For next GREATER OR EQUAL: pop when st.top() <= current
   ```

---

## Complexity Analysis

| Problem | Time | Space |
|---------|------|-------|
| Matching brackets | O(n) | O(n) |
| RPN evaluation | O(n) | O(n) |
| Next greater | O(n) | O(n) |
| Largest rectangle | O(n) | O(n) |

**Why O(n)?** Each element is pushed once and popped at most once.

---

## Stack vs Other Data Structures

| Need | Use |
|------|-----|
| LIFO order | Stack |
| FIFO order | Queue |
| Access both ends | Deque |
| Access middle | Not a stack problem |
| Random access | Array |

---

## Interview Tips

1. **Draw the stack state**: Show push/pop operations visually
2. **Explain what stack represents**: "Elements waiting for their next greater"
3. **Handle edge cases**: Empty input, all same elements
4. **Consider sentinel values**: Adding 0 at end of histogram avoids special cases
5. **Monotonic pattern**: Recognize the increasing/decreasing invariant

---

## Problems in This Category

| # | Problem | Stack Pattern |
|---|---------|---------------|
| 35 | Valid Parentheses | Matching |
| 36 | Min Stack | Augmented stack |
| 37 | Evaluate RPN | Expression evaluation |
| 38 | Daily Temperatures | Monotonic decreasing |
| 39 | Largest Rectangle Histogram | Monotonic increasing |
| 40 | Middle of Stack | Two-stack design |
