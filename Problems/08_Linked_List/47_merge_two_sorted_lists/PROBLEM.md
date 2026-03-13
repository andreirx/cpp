# Merge Two Sorted Lists

**Difficulty:** Easy
**Frequency:** High
**Category:** Linked List

## Problem Statement
Merge two sorted linked lists into one sorted list.

## Solution
```cpp
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (l1 && l2) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    tail->next = l1 ? l1 : l2;
    return dummy.next;
}
```

Dummy head pattern simplifies edge cases.
