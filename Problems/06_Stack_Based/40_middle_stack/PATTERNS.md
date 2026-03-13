# Patterns to Recognize - Middle Stack

## Pattern Category
**Custom Data Structure with Dual Containers**

## Recognition Triggers

1. **"O(1) access to middle"** - Need fast middle access
2. **"pushMiddle, popMiddle"** - Special operations
3. **"Design"** - Custom implementation

## Key Insight

Use two deques to maintain middle:
- Left deque: first half
- Right deque: second half (middle is at front)

Keep balanced: `right.size() == left.size()` or `right.size() == left.size() + 1`

## The Template

```cpp
class MiddleStack {
    deque<int> left;   // First half
    deque<int> right;  // Second half (includes middle)

    void balance() {
        if (right.size() > left.size() + 1) {
            left.push_back(right.front());
            right.pop_front();
        } else if (left.size() > right.size()) {
            right.push_front(left.back());
            left.pop_back();
        }
    }

public:
    void push(int x) {
        right.push_back(x);
        balance();
    }

    int pop() {
        int val = right.back();
        right.pop_back();
        balance();
        return val;
    }

    void pushMiddle(int x) {
        left.push_back(x);
        balance();
    }

    int popMiddle() {
        int val = right.front();
        right.pop_front();
        balance();
        return val;
    }
};
```

## Why Two Deques?

- Single stack: middle access is O(n)
- Two deques: keep middle at boundary = O(1)

## Visual Example

```
Operations: push(1), push(2), push(3), push(4), push(5)

After push(1): L=[], R=[1]        Middle=1
After push(2): L=[1], R=[2]       Middle=2
After push(3): L=[1], R=[2,3]     Middle=2
After push(4): L=[1,2], R=[3,4]   Middle=3
After push(5): L=[1,2], R=[3,4,5] Middle=3
```

## Time & Space Complexity

All operations: O(1) amortized
Space: O(n)

## Common Mistakes

1. **Balance after every operation**: Critical for O(1)
2. **Which deque holds middle**: Consistently use right.front()
3. **Off-by-one for odd/even size**: Invariant handles this

## Interview Discussion Points

1. **Common interview question.**
   - Tests data structure design skills
   - Shows understanding of deque
   - Maintaining invariants is key

2. **Why two deques, not one?**
   - Single deque: middle access O(n)
   - Two deques: middle at boundary O(1)
   - Classic two-container technique

3. **Why deque instead of vector?**
   - Need O(1) push/pop at both ends
   - `std::deque` provides this
   - `std::vector` is O(n) at front

4. **Balance invariant?**
   - `right.size() == left.size()` or `right.size() == left.size() + 1`
   - Middle is always `right.front()`
   - Balance after EVERY operation

## C++11 Specific Notes

```cpp
#include <deque>

// std::deque operations - all O(1)
std::deque<int> left, right;

// Back operations (like vector)
right.push_back(x);
right.pop_back();
right.back();

// Front operations (deque special)
right.push_front(x);
right.pop_front();
right.front();

// Size for balance check
if (right.size() > left.size() + 1) { }
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Container** | `std::deque<int>` | O(1) both ends |
| **Push** | `push_back`, `push_front` | Add to either end |
| **Pop** | `pop_back`, `pop_front` | Remove from either end |
| **Access** | `front()`, `back()` | Peek at ends |

**Key insight:** `std::deque` (double-ended queue) is perfect for this pattern - O(1) operations at both ends unlike `std::vector`.

## Interview Note

This is a common interview question. Shows:
- Data structure design skills
- Understanding of deque operations
- Maintaining invariants
