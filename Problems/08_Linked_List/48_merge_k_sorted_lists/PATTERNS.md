# Patterns to Recognize - Merge k Sorted Lists

## Pattern Category
**Min-Heap for k-way Merge**

## Recognition Triggers

1. **"Merge k sorted"** - Multiple lists to combine
2. **"Sorted order"** - Need smallest among k heads
3. **"Senior level"** - Interviewers ask this at senior interviews

## Key Insight

Use min-heap to always get smallest among k current elements.
Time: O(N log k) where N = total elements, k = number of lists.

## The Template

```cpp
ListNode* mergeKLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) {
        return a->val > b->val;  // Min-heap
    };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);

    // Add all heads to heap
    for (ListNode* list : lists) {
        if (list) pq.push(list);
    }

    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (!pq.empty()) {
        ListNode* node = pq.top();
        pq.pop();

        tail->next = node;
        tail = tail->next;

        if (node->next) {
            pq.push(node->next);
        }
    }

    return dummy.next;
}
```

## Alternative: Divide and Conquer

```cpp
ListNode* mergeKLists(vector<ListNode*>& lists) {
    if (lists.empty()) return nullptr;
    return mergeRange(lists, 0, lists.size() - 1);
}

ListNode* mergeRange(vector<ListNode*>& lists, int start, int end) {
    if (start == end) return lists[start];
    int mid = start + (end - start) / 2;
    ListNode* left = mergeRange(lists, start, mid);
    ListNode* right = mergeRange(lists, mid + 1, end);
    return mergeTwoLists(left, right);
}
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| Min-Heap | O(N log k) | O(k) |
| Divide & Conquer | O(N log k) | O(log k) |
| Naive (one by one) | O(Nk) | O(1) |

## Why O(N log k)?

- Each of N elements inserted/extracted from heap once
- Each heap operation is O(log k)
- Total: O(N log k)

## Common Mistakes

1. **Null check before pushing**: Skip null lists
2. **Heap comparison**: `>` for min-heap, `<` for max-heap
3. **Pushing next after pop**: Don't forget!

## Interview Discussion Points

1. **Senior-level question**
   - Combines heap knowledge with linked lists
   - Tests understanding of k-way merge pattern
   - May ask for divide & conquer alternative

2. **Why min-heap over sorting all elements?**
   - Sorting: O(N log N) time, need O(N) space for array
   - Heap: O(N log k) time, only O(k) space
   - k << N typically, so heap wins

3. **Heap vs Divide & Conquer?**
   - Both O(N log k) time
   - D&C: O(log k) space (recursive stack)
   - Heap: O(k) space but simpler to implement

4. **What if lists are very unequal in size?**
   - Heap still works efficiently
   - Short lists exhaust early, heap shrinks
   - No extra logic needed

## C++11 Specific Notes

```cpp
#include <queue>
#include <vector>
#include <functional>  // For std::greater if needed

// Lambda for custom comparator (C++11)
auto cmp = [](ListNode* a, ListNode* b) {
    return a->val > b->val;  // Min-heap: return true if a should come AFTER b
};

// Priority queue with custom comparator
std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(cmp)> pq(cmp);

// Note: C++11 requires passing cmp to constructor
// C++20 allows: priority_queue pq(cmp);

// Dummy head technique
ListNode dummy(0);  // Stack allocation
ListNode* tail = &dummy;
// ... build list ...
return dummy.next;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Min-Heap** | `std::priority_queue` with custom cmp | O(log k) extract min |
| **Comparator** | Lambda `[](a, b) { return a > b; }` | Min-heap (reverse default) |
| **Dummy Head** | `ListNode dummy(0)` | Simplify list building |
| **Container** | `std::vector<ListNode*>` | Underlying heap storage |

**Heap Comparator Gotcha:** Return `true` if first arg should come *after* second. For min-heap, return `a > b` (opposite of intuition!).

## Related Problems

- Merge Two Sorted Lists
- Smallest Range Covering Elements from K Lists
- Find K Pairs with Smallest Sums
