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

**Setup:**

```
        X nodes           Y nodes
head ─────────→ entry ─────────→ meeting point
                  ↑                    ↓
                  └────────────────────┘
                       C - Y nodes
                 (total cycle length = C)
```

- X = distance from head to cycle entry
- Y = distance from cycle entry to meeting point (within cycle)
- C = cycle length

**Phase 1 analysis (general case):**

When slow and fast meet:
- Slow has traveled X + Y steps
- Fast has traveled 2(X + Y) steps (twice slow's speed)
- Fast has also traveled X + Y + nC steps for some integer n ≥ 1 (fast entered
  the cycle and completed n full laps beyond slow's path)

Setting these equal:

```
2(X + Y) = X + Y + nC
X + Y = nC
X = nC - Y
```

Note: n ≥ 1 (fast must go around at least once to catch slow). The common
simplification assumes n = 1, but the proof works for any n.

**Phase 2 analysis:**

Start one pointer at head, one at the meeting point. Both advance one step at
a time. After X steps:

- Pointer from head: arrives at cycle entry (by definition, X steps from head)
- Pointer from meeting point: travels X = nC - Y steps forward
  - Currently Y nodes past cycle entry
  - After nC - Y more steps in a cycle of length C:
    position = (Y + nC - Y) mod C = nC mod C = 0 = cycle entry

Both pointers arrive at the cycle entry after exactly X steps. Since X is the
same for both, they meet there.

**Why multiples of C don't matter:** Any full lap around the cycle (C steps)
brings a pointer back to the same position. So nC - Y steps is equivalent to
C - Y steps within the cycle. The extra (n-1) laps are invisible.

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
