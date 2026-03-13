# Middle Stack (Design)

**Difficulty:** Medium
**Frequency:** High
**Category:** Stack, Design

## Problem Statement
Design a stack that supports push, pop, and getMiddle operations in O(1).

## Key Insight
Use a **doubly linked list** with a pointer to middle element.

When pushing:
- Add to end
- If size was even, middle moves right

When popping:
- Remove from end
- If size was odd, middle moves left

```cpp
class MiddleStack {
    struct Node {
        int val;
        Node *prev, *next;
        Node(int v) : val(v), prev(nullptr), next(nullptr) {}
    };

    Node *head = nullptr, *tail = nullptr, *mid = nullptr;
    int size = 0;

public:
    void push(int x) {
        Node* node = new Node(x);
        if (!head) {
            head = tail = mid = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        size++;
        // If size was even, move mid right
        if (size > 1 && size % 2 == 1) {
            mid = mid->next;
        }
    }

    int pop() {
        if (!tail) return -1;
        int val = tail->val;
        Node* toDelete = tail;

        if (size == 1) {
            head = tail = mid = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
            // If size was odd, move mid left
            if (size % 2 == 1) {
                mid = mid->prev;
            }
        }
        delete toDelete;
        size--;
        return val;
    }

    int getMiddle() {
        return mid ? mid->val : -1;
    }
};
```

This is a common interview question.
