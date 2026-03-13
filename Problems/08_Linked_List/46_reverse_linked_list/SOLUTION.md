# Reverse Linked List - Solution

## The Core Insight

Reverse pointers one by one. Each node's `next` should point to its predecessor instead of successor.

## Approach 1: Iterative

### Why It Works

Use three pointers: prev, curr, next. For each node, save next, reverse pointer, advance all pointers.

### Algorithm Steps

```
1. prev = null, curr = head
2. While curr != null:
   a. next = curr.next    // Save next node
   b. curr.next = prev    // Reverse pointer
   c. prev = curr         // Advance prev
   d. curr = next         // Advance curr
3. Return prev (new head)
```

### Walkthrough Example

```
1 → 2 → 3 → 4 → null

Step 1: prev=null, curr=1
        next=2, 1.next=null, prev=1, curr=2
        null ← 1   2 → 3 → 4

Step 2: prev=1, curr=2
        next=3, 2.next=1, prev=2, curr=3
        null ← 1 ← 2   3 → 4

Step 3: prev=2, curr=3
        next=4, 3.next=2, prev=3, curr=4
        null ← 1 ← 2 ← 3   4

Step 4: prev=3, curr=4
        next=null, 4.next=3, prev=4, curr=null
        null ← 1 ← 2 ← 3 ← 4

Return prev (4)
```

### Complexity
- Time: O(n)
- Space: O(1)

## Approach 2: Recursive

### Why It Works

Reverse the rest of the list, then fix the pointer from the next node back to current.

### Algorithm Steps

```
reverse(head):
  If head is null or head.next is null:
    Return head  // Base case

  newHead = reverse(head.next)  // Reverse rest
  head.next.next = head         // Point next node back to current
  head.next = null              // Current points to null

  Return newHead
```

### Walkthrough Example

```
reverse(1→2→3→null)
  reverse(2→3→null)
    reverse(3→null)
      return 3  // Base case

    // Back in reverse(2→3)
    newHead = 3
    2.next.next = 2  // 3.next = 2
    2.next = null    // 2→null
    // Now: 3→2→null
    return 3

  // Back in reverse(1→2→3)
  newHead = 3
  1.next.next = 1  // 2.next = 1
  1.next = null    // 1→null
  // Now: 3→2→1→null
  return 3
```

### Complexity
- Time: O(n)
- Space: O(n) for recursion stack

## C++ Implementation (Iterative)

```cpp
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr) {
        ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    return prev;
}
```

## C++ Implementation (Recursive)

```cpp
ListNode* reverseList(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* newHead = reverseList(head->next);
    head->next->next = head;
    head->next = nullptr;

    return newHead;
}
```

## Edge Cases

1. **Empty list**: Return null
2. **Single node**: Return that node unchanged
3. **Two nodes**: 1→2 becomes 2→1

## Variant: Reverse Between Positions m and n

```cpp
ListNode* reverseBetween(ListNode* head, int m, int n) {
    if (m == n) return head;

    ListNode dummy(0);
    dummy.next = head;
    ListNode* pre = &dummy;

    // Move to position before m
    for (int i = 1; i < m; i++) pre = pre->next;

    // Reverse n-m nodes
    ListNode* curr = pre->next;
    for (int i = 0; i < n - m; i++) {
        ListNode* next = curr->next;
        curr->next = next->next;
        next->next = pre->next;
        pre->next = next;
    }

    return dummy.next;
}
```

## Why Dummy Node Helps

When head might change (e.g., reverse from position 1), a dummy node simplifies handling:

```cpp
ListNode dummy(0);
dummy.next = head;
// ... modifications ...
return dummy.next;  // New head
```
