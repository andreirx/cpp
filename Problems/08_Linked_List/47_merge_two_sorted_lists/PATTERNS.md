# Patterns to Recognize - Merge Two Sorted Lists

## Pattern Category
**Dummy Head + Two Pointer Merge**

## Recognition Triggers

1. **"Merge sorted"** - Two-pointer comparison
2. **"Linked lists"** - Pointer manipulation
3. **"Maintain order"** - Take smaller element

## Key Insight: Dummy Head

Dummy head avoids edge cases with empty lists or first element.

## The Template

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

    tail->next = l1 ? l1 : l2;  // Attach remaining

    return dummy.next;
}
```

## Recursive Alternative

```cpp
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    if (!l1) return l2;
    if (!l2) return l1;

    if (l1->val <= l2->val) {
        l1->next = mergeTwoLists(l1->next, l2);
        return l1;
    } else {
        l2->next = mergeTwoLists(l1, l2->next);
        return l2;
    }
}
```

## Time & Space Complexity

| Method | Time | Space |
|--------|------|-------|
| Iterative | O(n + m) | O(1) |
| Recursive | O(n + m) | O(n + m) stack |

## Why Dummy Head?

Without dummy:
```cpp
ListNode* head = nullptr;
ListNode* tail = nullptr;
// Need special case for first element
if (!head) {
    head = l1->val <= l2->val ? l1 : l2;
    // ... complex logic
}
```

With dummy: Clean, no special cases.

## Common Mistakes

1. **Forgetting remaining list**: After loop, attach leftover
2. **Not advancing tail**: `tail = tail->next` after linking
3. **Returning dummy instead of dummy.next**

## Interview Discussion Points

1. **Common interview question**
   - Basic building block for merge k sorted lists
   - Tests pointer manipulation fundamentals
   - Know both iterative and recursive

2. **Why dummy head pattern?**
   - Avoids special case for first element
   - Clean code, fewer edge cases
   - Standard linked list technique

3. **Recursive vs iterative?**
   - Iterative: O(1) space, preferred
   - Recursive: O(n) stack space, elegant
   - Mention both in interview

4. **What if one list is much longer?**
   - `tail->next = l1 ? l1 : l2` handles it
   - Attach remaining list directly
   - No need to copy element by element

## C++11 Specific Notes

```cpp
// Stack allocation for dummy (no new/delete needed)
ListNode dummy(0);
ListNode* tail = &dummy;

// nullptr (C++11) for null checks
while (l1 != nullptr && l2 != nullptr) { }

// Ternary for remaining list
tail->next = l1 ? l1 : l2;

// Return: get actual head (skip dummy)
return dummy.next;

// Recursive base cases with nullptr
if (!l1) return l2;  // Implicit nullptr check
if (!l2) return l1;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Dummy Head** | Stack-allocated `ListNode` | Avoid `new`, simplify logic |
| **Null Check** | `nullptr` | C++11 type-safe |
| **Pointer Access** | `&dummy` | Get address of stack object |

**Building block:** This is the foundation for Merge K Sorted Lists, a senior-level question.

## Related Problems

- Merge k Sorted Lists (use heap)
- Sort List (merge sort)
- Merge Sorted Array (in-place)
