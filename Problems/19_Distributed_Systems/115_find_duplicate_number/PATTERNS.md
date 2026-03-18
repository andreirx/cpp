# Patterns to Recognize - Find the Duplicate Number

## Pattern Category
**Floyd's Cycle Detection on Implicit Graph** - Array as linked list.

## Recognition Triggers

1. **"Find duplicate"** with O(1) space constraint
2. **"n+1 integers in range [1,n]"** - Pigeonhole principle guarantees duplicate
3. **"Without modifying array"** - Can't sort or mark
4. **Values as pointers** - nums[i] is valid index

## Mental Model

```
Treat array as linked list:
  Node i points to node nums[i]

nums = [1, 3, 4, 2, 2]
       0  1  2  3  4

Implicit list from index 0:
  0 → 1 → 3 → 2 → 4 → 2 → 4 → 2 → ...
                  ↑_________↓
                     cycle!

Duplicate number (2) is the cycle entry point.
```

## Why This Works

- Values are in [1, n], so valid indices into array
- n+1 values, n possible values → duplicate exists (pigeonhole)
- Duplicate means two indices point to same node → cycle
- Find cycle entry = find duplicate

## Approaches

| Approach | Time | Space | Modifies Array |
|----------|------|-------|----------------|
| Sort | O(n log n) | O(1) or O(n) | Yes |
| HashSet | O(n) | O(n) | No |
| Mark negative | O(n) | O(1) | Yes |
| Floyd's | O(n) | O(1) | No |

## Floyd's Algorithm

```cpp
// Phase 1: Find meeting point
int slow = nums[0];
int fast = nums[0];
do {
    slow = nums[slow];
    fast = nums[nums[fast]];
} while (slow != fast);

// Phase 2: Find cycle entry
slow = nums[0];
while (slow != fast) {
    slow = nums[slow];
    fast = nums[fast];
}
return slow;
```

## Common Mistakes

1. **Starting from wrong position**: Start from nums[0], not 0
2. **Using `while` instead of `do-while`**: Need at least one iteration
3. **Wrong phase 2 start**: Reset slow to nums[0], not 0

## C++11 Specific Notes

```cpp
// Clean implementation
int findDuplicate(vector<int>& nums) {
    int slow = nums[0], fast = nums[0];

    // Find intersection
    do {
        slow = nums[slow];
        fast = nums[nums[fast]];
    } while (slow != fast);

    // Find entry
    slow = nums[0];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }

    return slow;
}
```

## Related Problems

- Linked List Cycle (LC 141)
- Linked List Cycle II (LC 142)
- Happy Number (LC 202)
