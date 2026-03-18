# Implement Queue using Stacks

**Difficulty:** Easy
**LeetCode:** 232
**Category:** Stack, Queue, Design

## Problem Statement

Implement a first-in-first-out (FIFO) queue using only two stacks. The implemented queue should support all the functions of a normal queue (`push`, `peek`, `pop`, and `empty`).

Implement the `MyQueue` class:
- `void push(int x)` Pushes element x to the back of the queue.
- `int pop()` Removes the element from the front and returns it.
- `int peek()` Returns the element at the front.
- `boolean empty()` Returns true if the queue is empty.

## Constraints

- `1 <= x <= 9`
- At most `100` calls to `push`, `pop`, `peek`, and `empty`.
- All calls to `pop` and `peek` are valid.

## Examples

### Example 1
```
Input:
["MyQueue", "push", "push", "peek", "pop", "empty"]
[[], [1], [2], [], [], []]

Output:
[null, null, null, 1, 1, false]

Explanation:
MyQueue myQueue = new MyQueue();
myQueue.push(1); // queue: [1]
myQueue.push(2); // queue: [1, 2]
myQueue.peek();  // return 1
myQueue.pop();   // return 1, queue: [2]
myQueue.empty(); // return false
```

## Follow-up

Can you implement the queue such that each operation is amortized O(1) time complexity?

## Key Interview Insight

This problem tests understanding of stack vs queue ordering and how to use one data structure to implement another. The amortized O(1) solution uses lazy transfer between stacks.
