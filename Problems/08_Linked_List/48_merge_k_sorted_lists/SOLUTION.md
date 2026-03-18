# Merge K Sorted Lists - Solution

## The Core Insight

Three approaches: brute force merge one by one (inefficient), divide and conquer (optimal), or min-heap (elegant).

## Approach 1: Min-Heap (Priority Queue)

### Why Heap?

Always extract the minimum among K list heads. Heap gives O(log k) extraction.

### Algorithm Steps

```
1. Create min-heap with head of each non-empty list
2. Create dummy node, tail = dummy
3. While heap not empty:
   a. Extract min node
   b. Attach to tail, advance tail
   c. If node.next exists, push to heap
4. Return dummy.next
```

### Walkthrough Example

```
lists = [[1,4,5], [1,3,4], [2,6]]

Heap: [(1,list0), (1,list1), (2,list2)]
Extract (1,list0), result: 1, push (4,list0)
Heap: [(1,list1), (2,list2), (4,list0)]

Extract (1,list1), result: 1→1, push (3,list1)
Heap: [(2,list2), (3,list1), (4,list0)]

Extract (2,list2), result: 1→1→2, push (6,list2)
...continue...

Final: 1→1→2→3→4→4→5→6
```

### Complexity
- Time: O(N log k) where N = total nodes
- Space: O(k) for heap

## Approach 2: Divide and Conquer

### Why It's Efficient

Pair up lists and merge, halving the count each round. Total: O(log k) rounds.

### Algorithm Steps

```
mergeKLists(lists):
  If empty: return null
  If one list: return it

  mid = lists.length / 2
  left = mergeKLists(lists[0..mid-1])
  right = mergeKLists(lists[mid..end])
  Return mergeTwoLists(left, right)
```

### Complexity
- Time: O(N log k)
- Space: O(log k) for recursion

## Approach 3: Merge One by One

```cpp
ListNode* result = nullptr;
for (auto list : lists) {
    result = mergeTwoLists(result, list);
}
return result;
```

**Time: O(kN)** - inefficient because early elements are merged repeatedly.

**Why O(kN):** Each merge produces a list that grows. With k lists of average
length n, and N = kn total nodes:

```
Merge 1: lists[0] + lists[1]  → process n + n = 2n nodes
Merge 2: result + lists[2]    → process 2n + n = 3n nodes
Merge 3: result + lists[3]    → process 3n + n = 4n nodes
...
Merge k-1: result + lists[k-1] → process (k-1)n + n = kn nodes

Total = 2n + 3n + 4n + ... + kn = n × (2 + 3 + ... + k) ≈ k²n/2 = O(kN)
```

The problem: the result list keeps getting longer, and each merge re-scans it.
Divide-and-conquer avoids this by always merging lists of similar size.

## Comparison

| Approach | Time | Space | Notes |
|----------|------|-------|-------|
| One by one | O(kN) | O(1) | Simple but slow |
| Divide & Conquer | O(N log k) | O(log k) | Optimal time, recursion |
| Min-Heap | O(N log k) | O(k) | Elegant, iterative |

## C++ Implementation (Min-Heap)

```cpp
ListNode* mergeKLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) {
        return a->val > b->val;  // Min-heap
    };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);

    for (auto list : lists) {
        if (list) pq.push(list);
    }

    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (!pq.empty()) {
        ListNode* node = pq.top(); pq.pop();
        tail->next = node;
        tail = tail->next;
        if (node->next) pq.push(node->next);
    }

    return dummy.next;
}
```

## C++ Implementation (Divide & Conquer)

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

## Edge Cases

1. **Empty input**: Return null
2. **Some lists empty**: Skip them
3. **All lists empty**: Return null
4. **K = 1**: Return that list
5. **K = 2**: Same as merge two lists

## Why Not Just Sort All Values?

Could extract all values, sort, create new list.
- Time: O(N log N)
- Space: O(N)

This ignores the sorted property of input lists and uses more space.
