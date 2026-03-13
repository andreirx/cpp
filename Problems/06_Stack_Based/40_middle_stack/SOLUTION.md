# Design Stack with Middle Operations - Solution

## The Core Insight

A regular stack only allows O(1) access at one end. To get O(1) middle access, we need a data structure that allows O(1) access at both ends AND the middle. A **doubly linked list** with a middle pointer achieves this.

## Approach: Doubly Linked List with Middle Pointer

### Data Structure

```cpp
struct Node {
    int val;
    Node* prev;
    Node* next;
};

class MiddleStack {
    Node* head;    // Top of stack
    Node* tail;    // Bottom of stack (for tracking middle)
    Node* mid;     // Middle element
    int size;
};
```

### Key Insight: Tracking Middle

When size changes, middle might shift by one position:
- After push: if size was even, mid shifts down (toward new element)
- After pop: if size becomes even, mid shifts up (toward top)

### Algorithm

**Push:**
```
1. Create new node
2. Insert at top (before head)
3. size++
4. If size == 1: mid = head
5. Else if size is even: mid = mid->prev  // Mid shifts toward top
```

**Pop:**
```
1. If empty: return error
2. val = head->val
3. Remove head
4. size--
5. If size is odd: mid = mid->next  // Mid shifts toward bottom
6. Return val
```

**PeekMiddle:**
```
Return mid->val
```

**PopMiddle:**
```
1. val = mid->val
2. newMid = (size % 2 == 0) ? mid->prev : mid->next
3. Remove mid from list
4. mid = newMid
5. size--
6. Return val
```

### Walkthrough Example

```
Push 1: [1], mid=1, size=1
Push 2: [2,1], size=2 (even), mid shifts → mid=2
Push 3: [3,2,1], size=3, mid stays at 2
Push 4: [4,3,2,1], size=4 (even), mid shifts → mid=3
Push 5: [5,4,3,2,1], size=5, mid stays at 3

PeekMiddle: returns 3

PopMiddle: remove 3
  [5,4,2,1], size=4 (even), mid=4

Pop: returns 5
  [4,2,1], size=3 (odd), mid shifts → mid=2
```

## Complexity Analysis

**All operations: O(1)**
- Doubly linked list allows O(1) insertion/deletion
- Middle pointer maintained incrementally

**Space: O(n)** for n elements

## Alternative: Two Stacks/Deques

Use two stacks to represent halves:

```cpp
deque<int> left;   // Top half (newer elements)
deque<int> right;  // Bottom half (older elements)

// Maintain: left.size() == right.size() OR left.size() == right.size() + 1
// Middle is left.back()
```

**Push:**
```
left.push_front(val);
if (left.size() > right.size() + 1) {
    right.push_front(left.back());
    left.pop_back();
}
```

**Pop:**
```
val = left.front();
left.pop_front();
if (left.size() < right.size()) {
    left.push_back(right.front());
    right.pop_front();
}
return val;
```

**PopMiddle:**
```
val = left.back();
left.pop_back();
if (left.size() < right.size()) {
    left.push_back(right.front());
    right.pop_front();
}
return val;
```

## C++ Implementation (Two Deques)

```cpp
class MiddleStack {
    deque<int> left, right;

    void balance() {
        if (left.size() > right.size() + 1) {
            right.push_front(left.back());
            left.pop_back();
        } else if (left.size() < right.size()) {
            left.push_back(right.front());
            right.pop_front();
        }
    }

public:
    void push(int val) {
        left.push_front(val);
        balance();
    }

    int pop() {
        int val = left.front();
        left.pop_front();
        balance();
        return val;
    }

    int peekMiddle() {
        return left.back();
    }

    int popMiddle() {
        int val = left.back();
        left.pop_back();
        balance();
        return val;
    }
};
```

## Edge Cases

1. **Empty stack**: Handle pop/peekMiddle on empty
2. **Single element**: Middle is that element
3. **Two elements**: Middle is typically the first (top)
4. **Alternating push/pop**: Balance logic tested

## Design Choice: Which Element is "Middle"?

For even size, two candidates. Common choices:
- Upper middle (closer to top): `(size-1)/2`
- Lower middle (closer to bottom): `size/2`

Clarify with interviewer which definition to use.
