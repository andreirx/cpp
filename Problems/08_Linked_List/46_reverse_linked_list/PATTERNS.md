# Patterns to Recognize - Reverse Linked List

## Pattern Category
**Pointer Manipulation / In-Place Reversal**

## Recognition Triggers

1. **"Reverse linked list"** - Classic interview question
2. **"In-place"** - O(1) space
3. **"Iterative AND recursive"** - Interviewers ask for both!

## Iterative Approach (3 Pointers)

```cpp
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr) {
        ListNode* next = curr->next;  // Save next
        curr->next = prev;            // Reverse link
        prev = curr;                  // Move prev forward
        curr = next;                  // Move curr forward
    }

    return prev;
}
```

## Recursive Approach

```cpp
ListNode* reverseList(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* newHead = reverseList(head->next);
    head->next->next = head;  // Reverse the link
    head->next = nullptr;     // Break old link

    return newHead;
}
```

## Visual Example (Iterative)

```
1 → 2 → 3 → null

Step 1: prev=null, curr=1
        1 → null, prev=1, curr=2

Step 2: prev=1, curr=2
        2 → 1, prev=2, curr=3

Step 3: prev=2, curr=3
        3 → 2, prev=3, curr=null

Return prev=3: 3 → 2 → 1 → null
```

## Time & Space Complexity

| Method | Time | Space |
|--------|------|-------|
| Iterative | O(n) | O(1) |
| Recursive | O(n) | O(n) call stack |

## Common Mistakes

1. **Losing next pointer**: Save `next` BEFORE modifying `curr->next`
2. **Returning wrong node**: Return `prev` (new head), not `curr`
3. **Forgetting null termination**: In recursive, set `head->next = nullptr`

## Interview Tips

When asked to implement both:
1. Start with iterative (more efficient)
2. Explain the three-pointer technique
3. Then show recursive for elegance

## Interview Discussion Points

1. **Common interview question**
   - Start with iterative (more practical, O(1) space)
   - Show recursive to demonstrate elegance
   - Explain tradeoffs

2. **Why three pointers?**
   - `prev`: new next for current node
   - `curr`: node being processed
   - `next`: saved to avoid losing rest of list

3. **Recursive intuition?**
   - Assume rest is already reversed
   - `head->next->next = head` makes next point back
   - `head->next = nullptr` breaks forward link

4. **Follow-up: Reverse k-group?**
   - Use same technique but track group boundaries
   - Connect reversed segments

## C++11 Specific Notes

```cpp
// ListNode definition (typically given)
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// nullptr (C++11) vs NULL
ListNode* prev = nullptr;

// No STL needed - pure pointer manipulation
// This is classic C++ memory management question

// Optional: using std::swap for clarity (but overkill here)
// std::swap(curr->next, prev);  // Not quite equivalent
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Null Pointer** | `nullptr` | C++11 type-safe null |
| **No STL Needed** | Raw pointers | Pure pointer manipulation |
| **Memory** | Stack variables | No heap allocation needed |

**Note:** This is a fundamental C++ problem testing pointer manipulation, not STL knowledge. This is a common C++ interview question.

## Related Problems

- Reverse Linked List II (reverse portion)
- Reverse Nodes in k-Group
- Palindrome Linked List
