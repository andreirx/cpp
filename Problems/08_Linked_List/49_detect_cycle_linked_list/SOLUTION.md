# Detect Cycle in Linked List - Solution

## The Core Insight

Use **Floyd's Cycle Detection** (tortoise and hare). Fast pointer moves 2 steps, slow moves 1 step. If cycle exists, they will meet.

## Why Fast/Slow Pointers Work

If there's a cycle:
- Fast enters cycle first
- Slow enters cycle later
- Fast "chases" slow within cycle
- Gap decreases by 1 each step → eventually meet

If no cycle:
- Fast reaches null → no cycle

## Approach: Floyd's Algorithm

### Algorithm Steps (Detect Cycle)

```
1. slow = head, fast = head
2. While fast != null AND fast.next != null:
   a. slow = slow.next
   b. fast = fast.next.next
   c. If slow == fast: return true (cycle found)
3. Return false (no cycle)
```

### Walkthrough Example

```
3 → 2 → 0 → -4
    ↑       ↓
    └───────┘

slow: 3 → 2 → 0 → -4 → 2 → 0
fast: 3 → 0 → 2 → -4 → 0 → 2 → ...

Step 1: slow=2, fast=0
Step 2: slow=0, fast=2
Step 3: slow=-4, fast=-4  ← Meet! Cycle exists.
```

## Finding Cycle Start (Follow-up)

After detecting cycle, find where it begins:

```
1. Reset slow to head
2. Move both slow and fast one step at a time
3. They meet at cycle start
```

### Why This Works

Mathematical proof:
- Let X = distance from head to cycle start
- Let Y = distance from cycle start to meeting point
- Fast traveled 2(X + Y), slow traveled X + Y
- Difference = X + Y = cycle length C (fast lapped slow)
- Distance from meeting point to cycle start = C - Y = X
- So moving X steps from both head and meeting point lands at cycle start

## C++ Implementation (Detect)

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

## C++ Implementation (Find Start)

```cpp
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            // Found cycle, now find start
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

## Complexity Analysis

**Time: O(n)**
- Detection: fast traverses at most 2n steps
- Finding start: at most n additional steps

**Space: O(1)**
- Only two pointers

## Alternative: HashSet

```cpp
bool hasCycle(ListNode* head) {
    unordered_set<ListNode*> seen;
    while (head) {
        if (seen.count(head)) return true;
        seen.insert(head);
        head = head->next;
    }
    return false;
}
```

**Time: O(n)**, **Space: O(n)**

Floyd's algorithm is preferred for O(1) space.

## Edge Cases

1. **Empty list**: No cycle (fast is null)
2. **Single node, no cycle**: fast->next is null
3. **Single node, self-loop**: Detected in first iteration
4. **Cycle at head**: Works correctly

## Visualization

```
No cycle:     1 → 2 → 3 → null
              Fast reaches null

Cycle:        1 → 2 → 3 → 4
                  ↑       ↓
                  └───────┘
              Fast and slow meet inside cycle
```
