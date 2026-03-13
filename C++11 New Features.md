# C++11 New Features


### Const and Const References
`const` enforces compile-time immutability. 
A `const` reference (`const T&`) binds an object to a reference without copying data, while preventing modification. It accepts both lvalues and rvalues (temporary objects).
**Under the hood:** A reference is typically implemented as an implicit pointer by the compiler. A `const T&` is equivalent to passing a raw pointer, but the compiler statically rejects any mutating operations. Objects declared `const` at compile time with static storage duration may be placed in read-only memory segments (e.g., `.rodata`). Attempting to cast away `const` and mutate such data yields undefined behavior (typically a hardware trap / segmentation fault).

### Deep Copy
A deep copy duplicates both the object structure and its dynamically allocated resources.
**Under the hood:** Requires implementing the Rule of Three (C++98) or Rule of Five (C++11). The copy constructor `T(const T&)` and copy assignment operator `T& operator=(const T&)` must allocate separate heap memory of equal size and copy the byte-level data or invoke element-wise copy constructors. Failing to do so results in a shallow copy, where two objects point to the same memory, leading to double-free corruption upon destruction.

### Move Semantics (C++11)
Move semantics eliminate expensive deep copies by transferring ownership of resources from temporary or explicitly designated objects.
**Under the hood:** C++11 introduces rvalue references (`T&&`). `std::move` is a static cast (`static_cast<T&&>`) that marks an object as a candidate for moving; it does not execute a move itself. The actual transfer occurs in the Move Constructor `T(T&&) noexcept` or Move Assignment Operator `T& operator=(T&&) noexcept`.
**Implementation:** The destination object "steals" the heap pointers, file descriptors, or handles from the source object. The source object's pointers are immediately set to `nullptr` (or a valid empty state). When the source object is subsequently destroyed, its destructor safely deletes `nullptr` (a no-op), bypassing resource deallocation.

### Smart Pointers (C++11)
Smart pointers use RAII (Resource Acquisition Is Initialization) to manage dynamic memory, ensuring automatic cleanup when the pointer goes out of scope.

1.  **`std::unique_ptr`**
    *   **Concept:** Exclusive, strict ownership.
    *   **Under the hood:** Wraps a raw pointer. The copy constructor and copy assignment operator are `= delete`. Ownership transfer strictly requires `std::move`.
    *   **Overhead:** Zero-overhead abstraction. The `sizeof(std::unique_ptr<T>)` equals `sizeof(T*)`, assuming no stateful custom deleter is provided.

2.  **`std::shared_ptr`**
    *   **Concept:** Shared ownership via reference counting.
    *   **Under the hood:** Consists of two pointers: one to the managed object, and one to a dynamically allocated "Control Block". The Control Block stores a thread-safe atomic `shared_count`, an atomic `weak_count`, and the deleter. 
    *   **Overhead:** The size is typically `2 * sizeof(T*)`. Constructing a `shared_ptr` with `new` requires two heap allocations (one for the object, one for the control block). `std::make_shared` optimizes this by allocating a single contiguous block of memory for both the object and the control block.

3.  **`std::weak_ptr`**
    *   **Concept:** Non-owning observer for `shared_ptr`.
    *   **Under the hood:** Points to the same Control Block as its parent `shared_ptr`. Constructing or destroying a `weak_ptr` atomic-increments/decrements the `weak_count`, not the `shared_count`. It prevents circular references (e.g., node A points to node B, node B points to node A). Accessing the object requires calling `.lock()`, which promotes it to a `shared_ptr` if the `shared_count` is greater than 0, ensuring thread-safe evaluation of the object's lifetime.

### Mutexes and Semaphores (C++11)
1.  **`std::mutex`**
    *   **Concept:** Mutual exclusion synchronization primitive.
    *   **Under the hood:** A wrapper around OS-level locking mechanisms (e.g., `pthread_mutex_t` on POSIX, Critical Section or SRWLock on Windows). Bare usage of `.lock()` and `.unlock()` is unsafe due to potential exceptions causing deadlocks.
    *   **Usage:** Exclusively managed via RAII objects. `std::lock_guard<std::mutex>` provides strict block-scoped locking. `std::unique_lock<std::mutex>` provides deferred locking, time-constrained locking, and is required for use with `std::condition_variable`.

2.  **Semaphores in C++11**
    *   **Concept:** Signaling mechanism to control access to a common resource by multiple processes/threads.
    *   **Under the hood:** C++11 does not have native semaphores (introduced in C++20 via `<semaphore>`). In C++11, a semaphore is implemented as a custom class wrapping a `std::mutex`, a `std::condition_variable`, and an `int count`. 
    *   **Implementation:** 
        *   `wait()` (P operation): Locks the mutex, waits on the condition variable until `count > 0`, decrements the count, and unlocks.
        *   `notify()` / `signal()` (V operation): Locks the mutex, increments the count, notifies the condition variable, and unlocks.
