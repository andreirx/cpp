# Linked List Manipulation

## Relevance

Linked lists test your **pointer manipulation** skills and understanding of reference-based data structures. They're fundamental to memory management, undo systems, and any scenario requiring efficient insertions/deletions.

**In practice**: Undo/redo stacks, LRU caches, document history, playlist management, and any ordered collection with frequent mid-list modifications.

---

## C++ STL Tools

```cpp
#include <list>            // Doubly-linked list (std::list)
#include <forward_list>    // Singly-linked list (std::forward_list)
#include <unordered_map>   // For LRU cache
#include <queue>           // For merge k sorted

// Node definition (usually provided)
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// For doubly-linked
struct DListNode {
    int val;
    DListNode* prev;
    DListNode* next;
    DListNode(int x) : val(x), prev(nullptr), next(nullptr) {}
};

// std::list operations (doubly-linked)
std::list<int> lst;
lst.push_back(x);          // O(1)
lst.push_front(x);         // O(1)
lst.pop_back();            // O(1)
lst.pop_front();           // O(1)
lst.splice(pos, other);    // O(1) - move elements
```

---

## Detection Patterns

### Linked List Problem Signals
| Signal | Example |
|--------|---------|
| "Given head of linked list" | Any linked list problem |
| "Reverse" | Reverse Linked List |
| "Merge sorted lists" | Merge Two/K Sorted |
| "Detect cycle" | Floyd's Algorithm |
| "Find middle" | Fast/slow pointers |
| "Remove nth from end" | Two-pointer technique |
| "LRU cache" | HashMap + Doubly Linked |

### Keywords
- "linked list", "head", "node"
- "reverse", "rotate"
- "cycle", "loop"
- "merge", "intersection"
- "middle", "kth from end"

---

## How to Think About These Problems

### The Pointer Mental Model

```
Linked list = chain of nodes connected by pointers

    head → [1] → [2] → [3] → [4] → null
            ↑     ↑     ↑     ↑
          node  node  node  node

To traverse: follow the arrows (node = node->next)
To modify: redirect the arrows
```

### The Three Pointer Pattern
```
For reversal and many operations:

prev    curr    next
 ↓       ↓       ↓
null ← [1]  →  [2] → [3] → null

Step: Save next, reverse link, advance
```

### Dummy Node Pattern
```
When head might change, use dummy:

dummy → [original head] → ... → null
  ↓
 prev

At end: return dummy->next
```

### Fast/Slow Pointer Pattern
```
Slow moves 1 step, fast moves 2 steps

For middle:
 S           F
[1] → [2] → [3] → [4] → [5] → null

When F reaches end, S is at middle

For cycle:
If cycle exists, fast and slow will meet inside cycle
```

---

## Solution Templates

### Reverse Linked List
```cpp
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* next = curr->next;  // Save next
        curr->next = prev;            // Reverse link
        prev = curr;                  // Advance prev
        curr = next;                  // Advance curr
    }

    return prev;  // New head
}

// Recursive version
ListNode* reverseListRecursive(ListNode* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    ListNode* newHead = reverseListRecursive(head->next);
    head->next->next = head;  // Reverse link
    head->next = nullptr;     // Prevent cycle

    return newHead;
}
```

### Merge Two Sorted Lists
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

### Merge K Sorted Lists (with Heap)
```cpp
ListNode* mergeKLists(std::vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) {
        return a->val > b->val;  // Min-heap
    };
    std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(cmp)> pq(cmp);

    // Add all heads to heap
    for (ListNode* head : lists) {
        if (head) pq.push(head);
    }

    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (!pq.empty()) {
        ListNode* smallest = pq.top();
        pq.pop();

        tail->next = smallest;
        tail = tail->next;

        if (smallest->next) {
            pq.push(smallest->next);
        }
    }

    return dummy.next;
}
```

### Detect Cycle (Floyd's Algorithm)
```cpp
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            return true;  // Cycle detected
        }
    }

    return false;  // No cycle
}

// Find cycle start
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // Find meeting point
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            // Reset slow to head
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;  // Cycle start
        }
    }

    return nullptr;
}
```

### Find Middle
```cpp
ListNode* findMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;  // Middle (or second middle if even length)
}
```

### LRU Cache
```cpp
class LRUCache {
    int capacity;
    std::list<std::pair<int, int>> cache;  // {key, value}
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map;

public:
    LRUCache(int cap) : capacity(cap) {}

    int get(int key) {
        if (map.find(key) == map.end()) {
            return -1;
        }

        // Move to front (most recently used)
        cache.splice(cache.begin(), cache, map[key]);
        return map[key]->second;
    }

    void put(int key, int value) {
        if (map.find(key) != map.end()) {
            // Update existing
            map[key]->second = value;
            cache.splice(cache.begin(), cache, map[key]);
            return;
        }

        if (cache.size() == capacity) {
            // Evict least recently used (back)
            int lruKey = cache.back().first;
            cache.pop_back();
            map.erase(lruKey);
        }

        // Insert at front
        cache.push_front({key, value});
        map[key] = cache.begin();
    }
};
```

### Remove Nth From End
```cpp
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0);
    dummy.next = head;

    ListNode* fast = &dummy;
    ListNode* slow = &dummy;

    // Move fast n+1 steps ahead
    for (int i = 0; i <= n; i++) {
        fast = fast->next;
    }

    // Move both until fast reaches end
    while (fast) {
        slow = slow->next;
        fast = fast->next;
    }

    // Remove node after slow
    ListNode* toDelete = slow->next;
    slow->next = slow->next->next;
    delete toDelete;

    return dummy.next;
}
```

---

## Common Patterns

### Dummy Node Usage
```cpp
// Use when head might be removed or changed
ListNode dummy(0);
dummy.next = head;
// ... operations ...
return dummy.next;
```

### Two Pointer Techniques
```cpp
// Find middle: slow/fast
// Find nth from end: advance first pointer by n
// Check palindrome: reverse second half and compare
// Find intersection: sync lengths, then traverse together
```

### In-Place Operations
```cpp
// Reversal, rotation, reordering
// Key: carefully update pointers without losing references
// Always save next before modifying current->next
```

---

## Common Mistakes

1. **Losing reference to next node**
   ```cpp
   // Wrong: lost access to rest of list
   curr->next = prev;
   curr = curr->next;  // Now points to prev!

   // Right: save next first
   ListNode* next = curr->next;
   curr->next = prev;
   curr = next;
   ```

2. **Not handling null head**
   ```cpp
   // Always check
   if (head == nullptr) return nullptr;
   ```

3. **Memory leaks (in interviews, usually ignored)**
   ```cpp
   // If required, delete removed nodes
   delete toRemove;
   ```

4. **Off-by-one in fast/slow**
   ```cpp
   // For middle: where fast starts affects which middle
   // For nth from end: count carefully
   ```

5. **Forgetting to terminate list**
   ```cpp
   // After reversal, old head->next should be null
   head->next = nullptr;
   ```

---

## Complexity Analysis

| Operation | Array | Linked List |
|-----------|-------|-------------|
| Access by index | O(1) | O(n) |
| Insert at front | O(n) | O(1) |
| Insert at end | O(1)* | O(n)† |
| Insert in middle | O(n) | O(1)‡ |
| Delete | O(n) | O(1)‡ |

*Amortized †Without tail pointer ‡Given pointer to location

---

## Interview Tips

1. **Draw it out**: Sketch nodes and pointers
2. **Use dummy node**: When head might change
3. **Walk through small example**: 2-3 nodes
4. **State pointer meanings**: "slow is at middle"
5. **Consider edge cases**: Empty list, single node, cycle

---

## Problems in This Category

| # | Problem | Key Technique |
|---|---------|---------------|
| 46 | Reverse Linked List | Three-pointer iteration |
| 47 | Merge Two Sorted Lists | Dummy node + comparison |
| 48 | Merge K Sorted Lists | Min-heap of heads |
| 49 | Detect Cycle | Floyd's algorithm |
| 50 | LRU Cache | HashMap + Doubly-linked list |
