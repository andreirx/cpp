## C++11 Associative Red-Black Tree Containers


### Associative Containers Base Architecture: The Red-Black Tree

All four standard associative containers (`std::set`, `std::multiset`, `std::map`, `std::multimap`) share the exact same underlying data structure: a **Self-Balancing Binary Search Tree**, specifically a **Red-Black Tree**. 

**Under the Hood Implementation (Core)**
The standard library uses a unified `_Rb_tree` implementation to minimize code duplication. The tree enforces strict balancing rules to guarantee logarithmic height. 
Every node in the tree is allocated individually on the heap and contains:
1.  `Node* _M_parent`: Required for amortized $O(1)$ iterator increment/decrement (finding in-order successor/predecessor without traversing from the root).
2.  `Node* _M_left`.
3.  `Node* _M_right`.
4.  `Color _M_color`: Typically a boolean or enum (`_S_red`, `_S_black`). Sometimes optimized into the unused lower bits of a pointer using alignment guarantees, though standard library implementations like libstdc++ generally prioritize portability over pointer-packing.
5.  `T _M_value_field`: The actual payload.

**Memory Characteristics**
Because every element is an isolated heap allocation connected via pointers, cache locality is inherently poor. Traversal triggers continuous cache misses. Memory overhead per element is high (typically 3 pointers + 1 color enum + padding = 25-32 bytes per node, excluding the payload).

***

### `std::set`

**Under the Hood Implementation**
Wraps the `_Rb_tree`. The value type `T` is simply the `Key`. The tree enforces a strict weak ordering criterion (typically `std::less<Key>`). Insertions check for equivalence (`!comp(a, b) && !comp(b, a)`); if an equivalent key exists, the insertion is rejected.

**Data Types**
Node payload is `const Key`. Keys are immutable to prevent corruption of the tree's sorting invariants.

**ASCII Illustration**
```text
           [Black: 20]
          /           \
 [Red: 10]             [Red: 30]
   /    \                /     \
[B:5]  [B:15]         [B:25]  [B:35]
```

**Big O Complexity**
*   **Search/Find:** $O(\log N)$.
*   **Insert:** $O(\log N)$ (includes search time plus $O(1)$ tree rotations).
*   **Erase:** $O(\log N)$.
*   **Increment/Decrement Iterator:** Amortized $O(1)$, worst-case $O(\log N)$.

**Typical Usage Scenarios**
Maintaining a dynamically updated, sorted collection of unique items. Fast membership testing when range queries (e.g., `lower_bound`, `upper_bound`) are required. Unsuitable if insertion/deletion performance is the primary bottleneck and order does not matter (use unordered variants instead).

***

### `std::multiset`

**Under the Hood Implementation**
Wraps the `_Rb_tree`. Identical to `std::set`, except the strict equivalence check during insertion does not reject duplicates. Equivalent elements are inserted as the right child of existing matching elements, maintaining stable relative ordering among duplicates (guaranteed in C++11).

**Data Types**
Node payload is `const Key`. 

**ASCII Illustration**
```text
           [Black: 20]
          /           \
 [Red: 20]             [Red: 30]   <-- Duplicate 20 inserted
   /    \                /     \       maintaining invariant
[B:5]  [B:20][B:25]  [B:35]
```

**Big O Complexity**
*   **Search/Find:** $O(\log N)$. Returns an iterator to the *first* element in a sequence of duplicates.
*   **Insert:** $O(\log N)$.
*   **Erase:** $O(\log N)$ for a single iterator. $O(\log N + C)$ when erasing by key, where $C$ is the number of matching elements.
*   **Count:** $O(\log N + C)$.

**Typical Usage Scenarios**
Priority queues where elements need to be iterated in order, or tracking multiple occurrences of ranked data (e.g., a balanced binary tree of process priorities where multiple processes can hold the same priority).

***

### `std::map`

**Under the Hood Implementation**
Wraps the `_Rb_tree`. The value type `T` is a pair. The tree strictly uses the `first` element of the pair (the Key) for all sorting comparisons and equivalence checks.

**Data Types**
Node payload is `std::pair<const Key, Value>`. The key is `const` to prevent tree corruption; the value is mutable.

**ASCII Illustration**
```text
               [Black: "K2":V2]
              /                \
   [Red: "K1":V1]           [Red: "K4":V4]
      /      \                 /      \
    NIL      NIL     [Black: "K3":V3] NIL
```

**Big O Complexity**
*   **Search/Find:** $O(\log N)$.
*   **Insert:** $O(\log N)$.
*   **Erase:** $O(\log N)$.
*   **`operator[]`:** $O(\log N)$. If the key is not found, default-constructs a new `Value` and inserts it.

**Typical Usage Scenarios**
Associative arrays requiring worst-case execution time guarantees (unlike hash maps, which have $O(N)$ worst-case). Dictionaries where data must be streamed, serialized, or presented in sorted order by key. Event scheduling where the key is a timestamp.

***

### `std::multimap`

**Under the Hood Implementation**
Wraps the `_Rb_tree`. Supports duplicate keys. Does not support `operator[]` or `.at()`, because a single key maps to an ambiguous number of values. Retrieving elements relies on `equal_range`, which returns a `std::pair` of iterators representing the `[start, end)` bounds of equivalent keys.

**Data Types**
Node payload is `std::pair<const Key, Value>`.

**ASCII Illustration**
```text
               [Black: "A":100]
              /                \
   [Red: "A":200]           [Red: "C":300]
      /      \                 /      \
    NIL    [Black: "B":400]  NIL      NIL
```

**Big O Complexity**
*   **Search (`equal_range`):** $O(\log N)$. Returns bounds.
*   **Insert:** $O(\log N)$.
*   **Erase:** $O(\log N + C)$ where $C$ is the number of erased duplicates.

**Typical Usage Scenarios**
One-to-many relationships requiring ordered traversal. Examples: An index of book keywords where one keyword appears on multiple distinct pages; DNS routing tables mapping a single domain to multiple ordered IP addresses.

---

**Unique Sets and Custom Comparators: `std::set`**
```cpp
#include <set>

struct DeviceNode {
    int priority;
    int hardware_id;

    // Strict weak ordering required to maintain Red-Black Tree invariants.
    // Must return false for equal elements.
    bool operator<(const DeviceNode& rhs) const {
        if (priority == rhs.priority) return hardware_id < rhs.hardware_id;
        return priority < rhs.priority;
    }
};

void set_operations() {
    std::set<DeviceNode> system_devices = {{1, 100}, {5, 200}, {1, 101}};

    // CRITICAL: Always use the member function lower_bound for O(log N) tree traversal.
    // std::lower_bound(system_devices.begin(), system_devices.end(), ...) performs O(N) 
    // iterator advancements because tree iterators are Bidirectional, not Random Access.
    auto it = system_devices.lower_bound({1, 101}); 
    
    if (it != system_devices.end()) {
        // it->priority is immutable (const) to prevent breaking tree structure.
    }
}
```

**Key-Value Pair Operations: `std::map`**
```cpp
#include <map>
#include <string>

void map_operations() {
    std::map<int, std::string> error_states;

    // operator[]: Searches the tree. If key 404 does not exist, it allocates a new tree node,
    // default-constructs the value (empty string), and returns a reference for assignment.
    error_states[404] = "Not Found"; 

    // emplace: Constructs the std::pair<const int, std::string> directly in the node payload.
    // Returns std::pair<iterator, bool>. The bool is false if the key already existed.
    error_states.emplace(500, "Internal Fault");
}
```
