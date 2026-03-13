# Patterns to Recognize - Detect Cycle in Linked List

## Pattern Category
**Floyd's Tortoise and Hare**

## Recognition Triggers

1. **"Detect cycle"** - Loop detection
2. **"Linked list"** - Pointer following
3. **"O(1) space"** - Can't use hash set

## Key Insight: Floyd's Algorithm

Fast pointer moves 2 steps, slow moves 1 step.
If cycle exists, they will meet inside the cycle.

## Detect Cycle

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

## Find Cycle Start

After detection, reset one pointer to head.
Move both at same speed - they meet at cycle start.

```cpp
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // Phase 1: Find meeting point
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) break;
    }

    if (!fast || !fast->next) return nullptr;

    // Phase 2: Find cycle start
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }

    return slow;
}
```

## Why Phase 2 Works (Math)

Let:
- Distance to cycle start = a
- Cycle length = c
- Distance from cycle start to meeting point = b

At meeting: slow traveled `a + b`, fast traveled `a + b + nc` for some n.
Since fast = 2 × slow: `2(a + b) = a + b + nc`
Therefore: `a = nc - b = (n-1)c + (c - b)`

Moving from head and meeting point at same speed → meet at cycle start!

## Time & Space Complexity

- Time: O(n)
- Space: O(1)

## Common Mistakes

1. **Checking fast AND fast->next**: Both needed before moving fast
2. **Initializing both at head**: Not one at head, one at head->next
3. **Phase 2: comparing nodes, not values**

## Interview Discussion Points

1. **Why does Floyd's algorithm work?**
   - Fast catches slow because relative speed is 1
   - In cycle, they must meet
   - Mathematical proof exists (see "Why Phase 2 Works")

2. **Alternative: hash set?**
   - Store visited nodes in `unordered_set<ListNode*>`
   - O(n) space vs Floyd's O(1)
   - Less elegant but valid

3. **Why check both fast AND fast->next?**
   - `fast->next->next` needs both to exist
   - Single node or null: fast becomes null first
   - Prevents null pointer dereference

4. **Applications beyond linked lists:**
   - Happy Number: digit sum sequence
   - Find duplicate in array [1,n]
   - Any repeated function application

## C++11 Specific Notes

```cpp
// Pure pointer manipulation - no STL needed
ListNode* slow = head;
ListNode* fast = head;

// nullptr (C++11) for null checks
while (fast != nullptr && fast->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) return true;
}

// Alternative with hash set (less efficient)
#include <unordered_set>
std::unordered_set<ListNode*> visited;
while (head) {
    if (visited.count(head)) return true;
    visited.insert(head);
    head = head->next;
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Pointers** | Raw `ListNode*` | No STL needed for Floyd |
| **Null Check** | `nullptr` | C++11 type-safe null |
| **Alternative** | `std::unordered_set<ListNode*>` | O(n) space solution |

**Classic Algorithm:** Floyd's cycle detection is a fundamental algorithm. Know it cold for interviews.

## Related Problems

- Linked List Cycle II (find start)
- Happy Number (cycle in number sequence)
- Find the Duplicate Number
