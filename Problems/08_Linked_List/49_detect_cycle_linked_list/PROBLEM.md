# Detect Cycle in Linked List

**Difficulty:** Easy
**Category:** Linked List, Two Pointers

## Problem Statement
Return true if linked list has a cycle.

## Key Insight
**Floyd's Tortoise and Hare**: slow moves 1 step, fast moves 2 steps. If cycle exists, they meet.

```cpp
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}
```

## Finding Cycle Start (Follow-up)
When they meet, move one pointer to head. Move both 1 step at a time. They meet at cycle start.

```cpp
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;
}
```
