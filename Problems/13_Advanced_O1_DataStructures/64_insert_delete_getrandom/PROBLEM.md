# Insert Delete GetRandom O(1)

## Problem Statement

Implement the `RandomizedSet` class:

- `RandomizedSet()` - Initialize the data structure
- `bool insert(int val)` - Insert if not present. Return true if inserted, false if already exists.
- `bool remove(int val)` - Remove if present. Return true if removed, false if not found.
- `int getRandom()` - Return a random element. Each element must have **equal probability**.

**All operations must be O(1) average time complexity.**

---

## Constraints

- `-2^31 <= val <= 2^31 - 1`
- At most `2 * 10^5` calls to `insert`, `remove`, and `getRandom`
- There will be at least one element when `getRandom` is called

---

## Examples

### Example 1
```
Input:
["RandomizedSet", "insert", "remove", "insert", "getRandom", "remove", "insert", "getRandom"]
[[], [1], [2], [2], [], [1], [2], []]

Output:
[null, true, false, true, 2, true, false, 2]

Explanation:
RandomizedSet rs = new RandomizedSet();
rs.insert(1);   // true, set = {1}
rs.remove(2);   // false, 2 not in set
rs.insert(2);   // true, set = {1, 2}
rs.getRandom(); // 1 or 2 with equal probability
rs.remove(1);   // true, set = {2}
rs.insert(2);   // false, already in set
rs.getRandom(); // 2 (only element)
```

---

## Key Insights

1. **The Challenge**: No single data structure supports all three in O(1):
   - `unordered_set`: O(1) insert/remove, but no random access
   - `vector`: O(1) random access, but O(n) delete from middle

2. **The Solution**: Combine both with cross-referencing:
   - `vector<int>` for random index access
   - `unordered_map<int, int>` for value → index mapping

3. **The Trick**: **Swap-and-Pop**
   - To delete, swap target with last element
   - Pop the back (O(1))
   - Update the map for the swapped element

---

## Why This Works

```
Before remove(3):
  Vector: [1, 3, 5, 7]   indices: 0, 1, 2, 3
  Map:    {1→0, 3→1, 5→2, 7→3}

Step 1: Swap 3 with last (7)
  Vector: [1, 7, 5, 3]
  Map:    {1→0, 3→1, 5→2, 7→1}   ← update 7's index

Step 2: Pop back
  Vector: [1, 7, 5]
  Map:    {1→0, 5→2, 7→1}        ← erase 3

Result: O(1) deletion with maintained random access
```

---

## Variant: With Duplicates

If duplicates are allowed (`RandomizedMultiset`):
- Map becomes `value → set<indices>`
- On delete, remove one index from the set
- More complex but same principle
