## C++11 Standard String


### Standard Strings (`std::string`)

`std::string` is a typedef for `std::basic_string<char>`. It manages a dynamic, null-terminated array of characters. 

#### Under the Hood

**C++11 Standard Changes:** C++11 strictly banned the Copy-On-Write (COW) implementation previously used by many compilers. The standard mandated that iterators and references to characters must not be invalidated when a copy of the string is modified. This forced implementations to adopt eager copying and the **Small String Optimization (SSO)**.

**Small String Optimization (SSO):**
Memory allocation on the heap is an expensive operation. To avoid this for small text, `std::string` utilizes a `union` to store short strings directly within the object's footprint (stack or embedding object), bypassing heap allocation. 

Typical object size on a 64-bit architecture is 24 or 32 bytes.
The internal structure operates conceptually as follows:

```cpp
// Conceptual representation of typical SSO layout (e.g., libc++)
struct StringConcept {
    static const size_t SSO_CAPACITY = 22; // Varies by implementation

    union {
        // Heap Layout
        struct {
            char* ptr;
            size_t size;
            size_t capacity;
        } heap;

        // SSO Layout
        struct {
            char data[SSO_CAPACITY + 1]; // +1 for null terminator
            unsigned char size; // Or stored implicitly in the last byte
        } sso;
    };
};
```

**Memory Layout Diagrams**

*Scenario A: SSO State (String length <= 22 characters)*
```text[ std::string Object footprint: 24 bytes ]
+-------------------------------------------------------------+
| SSO Buffer (char data[23])                | SSO Size (1B)   |
| 'H' 'e' 'l' 'l' 'o' '\0' x x x x x x x ...| 5               |
+-------------------------------------------------------------+
(No heap allocation occurs. Cache locality is maximal.)
```

*Scenario B: Heap State (String length > 22 characters)*
```text
[ std::string Object footprint: 24 bytes ]
+------------------------+-------------------+-------------------+
| char* ptr              | size_t size       | size_t capacity   |
| 0x00005555ABCD1230  ---|-> 28              | 32                |
+------------------------+-------------------+-------------------+
        |
        v[ Heap Memory Allocation: 32 bytes ]
+---------------------------------------------------------------+
| 'T' 'h' 'i' 's' ' ' 'i' 's' ' ' 'a' ' ' 'l' 'o' 'n' 'g' ' '...|
+---------------------------------------------------------------+
```

#### Big-O Complexity

*   **Access (`operator[]`, `.at()`):** O(1).
*   **Size / Capacity Check:** O(1).
*   **Append (`push_back`, `+=`):** Amortized O(1). Reallocation occurs scaling exponentially (typically 1.5x or 2x growth factor) when `size == capacity`.
*   **Insert / Erase (at end):** O(1).
*   **Insert / Erase (in middle/front):** O(N), as trailing elements must be shifted via `memmove`.
*   **Copy Construction (`string(const string&)`):** O(N) if heap-allocated, O(1) if SSO.
*   **Move Construction (`string(string&&)`):** O(1). Pointers are stolen. If the source string is in SSO mode, a constant-time memory copy of the short buffer occurs instead.
*   **Find (`.find()`):** Worst-case O(N * M) where N is string length and M is substring length. Implementations often use optimized SIMD instructions (e.g., SSE/AVX) rather than complex algorithms like KMP, yielding near O(N) in practical execution.

#### Typical Usage Scenarios

1.  **Serialization/Deserialization:** Packing and unpacking structured data into byte streams.
2.  **Lookup Keys:** `std::string` provides strict weak ordering (`operator<`) and a standard hash function (`std::hash<std::string>`), making it the default key type for `std::map` and `std::unordered_map`.
3.  **Buffer Management:** Used as a raw byte buffer (e.g., `std::string buf; buf.resize(1024); read(fd, &buf[0], 1024);`) since C++11 guarantees contiguous memory storage.

#### Implementation & Usage Examples

```cpp
#include <iostream>
#include <string>
#include <utility>

// 1. Pass by const reference to avoid O(N) deep copies
void processText(const std::string& text) {
    // Read-only access, no allocation penalty
    if (!text.empty()) {
        char first = text[0]; // O(1)
    }
}

// 2. Pass by value then move (C++11 idiom for constructors taking strings)
class LogEntry {
    std::string message;
public:
    // Takes by value (handles lvalues via copy, rvalues via move).
    // std::move transfers ownership into the class member without extra allocation.
    explicit LogEntry(std::string msg) : message(std::move(msg)) {}
};

int main() {
    // SSO string: No heap allocation. Data lives on the stack.
    std::string shortStr = "Short"; 

    // Heap string: Exceeds typical SSO capacity. Triggers dynamic allocation.
    std::string longStr = "This string is explicitly long enough to bypass SSO.";

    // Pre-allocating to avoid reallocation overhead during concatenation
    std::string buffer;
    buffer.reserve(1024); // Allocates 1024 bytes on the heap immediately. O(N) once.
    
    // Amortized O(1) appends, but strict O(1) here because of reserve()
    for (int i = 0; i < 100; ++i) {
        buffer += "A"; 
    }

    // Move semantics usage
    std::string source = "Critical Data";
    std::string destination = std::move(source);
    // 'destination' now owns the heap pointer or SSO buffer of "Critical Data".
    // 'source' is in a valid but unspecified empty state.

    return 0;
}
```
