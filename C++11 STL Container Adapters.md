## C++11 STL Container Adapters


### Container Adaptors Base Architecture

Container adaptors are not distinct data structures. They act as restrictive wrappers around existing sequence containers (`std::vector`, `std::deque`, `std::list`). They disable iterators and hide the underlying container's public interface, exposing only specific methods to enforce strict data access patterns (LIFO, FIFO, or Priority-based).

By default, they use composition. The underlying container is stored as a protected member variable named `c`.

> [!WARNING]
> **Interview Trap: No Iterators and No `clear()`**
> Be highly aware that you **cannot iterate** through `std::stack`, `std::queue`, or `std::priority_queue`. If an interviewer asks you to print the contents of a queue, you must `pop` them out one by one (perhaps into a copy). 
> Furthermore, these adaptors **do not possess a `clear()` method**! To empty them instantly, assign an empty instance to them: `my_stack = std::stack<int>();`.

***

### `std::stack`

**Under the Hood Implementation**
Enforces LIFO (Last-In, First-Out).
The default underlying container is `std::deque<T>`. It maps:
*   `push()` to `c.push_back()`
*   `pop()` to `c.pop_back()`
*   `top()` to `c.back()`
`std::deque` is preferred over `std::vector` because `deque` allocates memory in discrete chunks. This prevents the large $O(N)$ data copying that occurs when a `vector` exhausts its capacity and reallocates. `std::vector` or `std::list` can be explicitly specified as the backing container if memory contiguity or specific allocation patterns are required.

**Data Types**
`std::stack<T, Container = std::deque<T>>`

**ASCII Illustration**
```text
      Push  Pop
        |    ^
        v    |
      +--------+
Top ->|   40   |  <-- c.back()
      +--------+
      |   30   |
      +--------+
      |   20   |
      +--------+
      |   10   |  <-- c.front()
      +--------+
```

**Big O Complexity**
*   **Push / Emplace:** $O(1)$
*   **Pop:** $O(1)$
*   **Top:** $O(1)$
*   **Size / Empty:** $O(1)$

**Typical Usage Scenarios**
Depth-First Search (DFS) algorithms. Call stack simulation. Expression parsing (e.g., Shunting Yard algorithm, Abstract Syntax Tree evaluation). Undo mechanisms in state machines.

> [!WARNING]
> **Interview Trap: `pop()` returns `void`**
> In many languages (Java, Python, JS), popping a stack returns the popped element. In C++, `std::stack::pop()` strictly returns `void`. 
> You **must** call `int val = my_stack.top();` followed by `my_stack.pop();`. 
> *Why?* Exception safety. If `pop()` returned a value by value, and the copy constructor of that generic object threw an exception, the element would be removed from the stack but lost forever. By separating them, you read the value safely first, and only destruct it via `pop()` once you've secured a copy. Interviewers expect you to know this separation!

***

### `std::queue`

**Under the Hood Implementation**
Enforces FIFO (First-In, First-Out).
The default underlying container is `std::deque<T>`. It maps:
*   `push()` to `c.push_back()`
*   `pop()` to `c.pop_front()`
*   `front()` to `c.front()`
*   `back()` to `c.back()`
`std::vector` cannot be used as the backing container for `std::queue` because `std::vector` lacks a `pop_front()` method (which would require an $O(N)$ shift of all elements). `std::list` is a valid alternative if extreme pointer stability is needed.

**Data Types**
`std::queue<T, Container = std::deque<T>>`

**ASCII Illustration**
```text
          +----+----+----+----+
Pop <---  | 10 | 20 | 30 | 40 | <--- Push
          +----+----+----+----+
            ^              ^
          Front           Back
```

**Big O Complexity**
*   **Push / Emplace:** $O(1)$
*   **Pop:** $O(1)$
*   **Front / Back:** $O(1)$

**Typical Usage Scenarios**
Breadth-First Search (BFS) algorithms. Task scheduling. Inter-thread message buffering. I/O request queues where strict ordering must be preserved.

> [!WARNING]
> **Interview Trap: `pop()` returns `void`**
> Just like `std::stack`, `std::queue::pop()` returns `void`. You must retrieve the value via `my_queue.front()` or `my_queue.back()` **before** calling `pop()`. If you try to do `int task = my_queue.pop();` your code will fail to compile.

***

### `std::priority_queue`

**Under the Hood Implementation**
Enforces access to the "largest" element as defined by a comparator. 
The default underlying container is `std::vector<T>`. It is implemented as a **Binary Max-Heap** represented as a contiguous array.
It does not use standard container push/pop directly. Instead, it relies on `<algorithm>` heap operations applied to the underlying vector:
*   `push()` calls `c.push_back()` followed by `std::push_heap()` (sifts the element up the tree).
*   `pop()` calls `std::pop_heap()` (swaps root with the last element, sifts the new root down), followed by `c.pop_back()`.
*   `top()` calls `c.front()`.
The default comparator is `std::less<T>`, which counter-intuitively creates a Max-Heap because `std::pop_heap` moves the largest element to the end of the sequence.

**Data Types**
`std::priority_queue<T, Container = std::vector<T>, Compare = std::less<typename Container::value_type>>`

**ASCII Illustration**
```text
Conceptual Tree:
           [100]           <-- Top (Index 0)
          /     \
      [80]       [90]      <-- Indices 1, 2
      /  \       /  \
   [30]  [40] [70]  [10]   <-- Indices 3, 4, 5, 6

Underlying std::vector Memory:
+-----+----+----+----+----+----+----+
| 100 | 80 | 90 | 30 | 40 | 70 | 10 |
+-----+----+----+----+----+----+----+
   0    1    2    3    4    5    6
Parent(i) = (i - 1) / 2
LeftChild(i) = 2i + 1
RightChild(i) = 2i + 2
```

**Big O Complexity**
*   **Push / Emplace:** $O(\log N)$ (Heap sift-up)
*   **Pop:** $O(\log N)$ (Heap sift-down)
*   **Top:** $O(1)$
*   **Construction from range:** $O(N)$ using `std::make_heap` (bottom-up heap construction, strictly faster than $N$ individual pushes).

**Typical Usage Scenarios**
Dijkstra's Shortest Path algorithm. A* Pathfinding. Processing events strictly by timestamp or priority level. Computing Top-K elements in a continuous data stream.

> [!WARNING]
> **Interview Trap: `pop()` returns `void`**
> Again, `std::priority_queue::pop()` returns `void`. You must retrieve the highest priority value via `my_pq.top()` **before** calling `pop()`. 
> Also remember that the default is a **Max-Heap**. To make a Min-Heap (frequently asked for Top-K problems), you must explicitly use `std::priority_queue<T, std::vector<T>, std::greater<T>>`.

***

### Chapter 2: Container Adaptors Examples

**Standard Stack and Queue**
```cpp
#include <stack>
#include <queue>
#include <vector>

void adapter_standard_operations() {
    // std::stack mapping to deque
    std::stack<int> memory_addresses;
    memory_addresses.push(0x1000);
    memory_addresses.emplace(0x1004); // Constructs directly in underlying deque
    
    int top_addr = memory_addresses.top(); // 0x1004
    memory_addresses.pop(); // Returns void. Requires separate top() and pop() for exception safety.

    // std::queue mapping to deque
    std::queue<int> task_ids;
    task_ids.push(1);
    task_ids.push(2);
    
    int next_task = task_ids.front(); // 1
    task_ids.pop();
}
```

**Priority Queue: Min-Heap and Custom Comparators**
```cpp
#include <queue>
#include <vector>

struct NodeCost {
    int node_id;
    int cost;
    
    NodeCost(int id, int c) : node_id(id), cost(c) {}
};

// Custom comparator for Min-Heap.
// Must return true if lhs has LOWER priority than rhs.
// For a Min-Heap, larger costs should have lower priority (sink to bottom).
struct GreaterCost {
    bool operator()(const NodeCost& lhs, const NodeCost& rhs) const {
        return lhs.cost > rhs.cost; 
    }
};

void priority_queue_operations() {
    // Default Max-Heap. Largest int is at top().
    std::priority_queue<int> max_heap;
    max_heap.push(50);
    max_heap.push(100); // 100 becomes top()

    // Min-Heap using standard library comparator
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
    min_heap.push(50);
    min_heap.push(10);  // 10 becomes top()

    // Custom Min-Heap for complex structs
    // Requires specifying the generic type, the container, and the comparator type.
    std::priority_queue<NodeCost, std::vector<NodeCost>, GreaterCost> frontier;
    frontier.emplace(1, 500);
    frontier.emplace(2, 150); // Becomes top() because 150 < 500
    
    // To process:
    while(!frontier.empty()) {
        NodeCost current = frontier.top();
        frontier.pop(); // O(log N) heap reorganization
        // Process current...
    }
}
```
