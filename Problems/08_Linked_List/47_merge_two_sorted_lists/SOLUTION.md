# Merge Two Sorted Lists - Solution

## The Core Insight

Compare heads of both lists, attach smaller one to result, advance that list's pointer. Repeat until one list is exhausted.

## Approach 1: Iterative with Dummy Node

### Why Dummy Node?

Simplifies handling the first node (no special case for empty result).

### Algorithm Steps

```
1. Create dummy node
2. tail = dummy
3. While l1 and l2 both not null:
   a. If l1.val <= l2.val:
      tail.next = l1
      l1 = l1.next
   b. Else:
      tail.next = l2
      l2 = l2.next
   c. tail = tail.next
4. tail.next = l1 or l2 (whichever remains)
5. Return dummy.next
```

### Walkthrough Example

```
l1: 1→2→4
l2: 1→3→4

dummy→?  tail=dummy

Compare 1,1: 1<=1, attach l1
dummy→1  l1=2→4, tail=1

Compare 2,1: 2>1, attach l2
dummy→1→1  l2=3→4, tail=1

Compare 2,3: 2<=3, attach l1
dummy→1→1→2  l1=4, tail=2

Compare 4,3: 4>3, attach l2
dummy→1→1→2→3  l2=4, tail=3

Compare 4,4: 4<=4, attach l1
dummy→1→1→2→3→4  l1=null, tail=4

l1 null, attach remaining l2
dummy→1→1→2→3→4→4

Return 1→1→2→3→4→4
```

## Approach 2: Recursive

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

**Time: O(n+m)**, **Space: O(n+m)** for recursion stack

## Complexity Analysis (Iterative)

**Time: O(n + m)** where n, m are list lengths

**Space: O(1)** - only pointer variables

## C++ Implementation (Iterative)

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

## Edge Cases

1. **Both empty**: Return null
2. **One empty**: Return the other
3. **One element each**: Compare and connect
4. **All elements of l1 < all of l2**: l1 then l2

## Why `<=` Not `<`?

Stability: when values are equal, we take from l1 first. This maintains relative order of equal elements.

## Building Block for Merge K Lists

This function is a key component:
- Merge K lists by repeatedly merging pairs
- Or use with priority queue

```cpp
// Merge with divide and conquer
ListNode* mergeKLists(vector<ListNode*>& lists, int start, int end) {
    if (start == end) return lists[start];
    int mid = (start + end) / 2;
    ListNode* left = mergeKLists(lists, start, mid);
    ListNode* right = mergeKLists(lists, mid + 1, end);
    return mergeTwoLists(left, right);
}
```
