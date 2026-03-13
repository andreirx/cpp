Here are 5 additional "Architectural Class" problems. These problems, like the LFU Cache or Snapshot Array, require composing standard STL containers to create a custom data structure with strict time complexity requirements. They are common in high-level system design interviews.

### 1. Range Module (Dynamic Interval Management)
**Mechanism:** Track a set of half-open intervals `[left, right)`. Support adding a range, removing a range, and querying if a range is fully tracked. All operations should be roughly O(\log N).
**Real-world Analogy:** Memory Management Unit (MMU) tracking allocated memory pages.

**Implementation Strategy:**
*   **Data Structure:** `std::map<int, int>` mapping `Start -> End`.
*   **Invariant:** No two intervals in the map overlap or touch. If we insert `[1, 5)` and `[5, 10)`, they merge into `[1, 10)`.
*   **Logic:**
    *   **Add:** Use `upper_bound` to find the first interval that starts *after* our new range starts. Move iterator backward to check for overlap. Merge overlapping intervals into one, deleting the subsumed ones.
    *   **Remove:** Similar to Add, but "cuts" holes in existing intervals. This might result in one interval splitting into two.
    *   **Query:** `upper_bound` to find the interval starting \le query.start. Check if it covers query.end.

```cpp
#include <map>
#include <algorithm>

class RangeModule {
    // Map: Start -> End
    std::map<int, int> intervals;

public:
    void addRange(int left, int right) {
        auto it = intervals.upper_bound(left);
        // Check previous interval: does it overlap or touch?
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second >= left) {
                left = prev->first;
                right = std::max(right, prev->second);
                intervals.erase(prev);
            }
        }

        // Check next intervals: do they overlap?
        while (it != intervals.end() && it->first <= right) {
            right = std::max(right, it->second);
            it = intervals.erase(it);
        }
        
        intervals[left] = right;
    }

    bool queryRange(int left, int right) {
        auto it = intervals.upper_bound(left);
        if (it == intervals.begin()) return false;
        // Check the interval strictly to the left of our query start
        return std::prev(it)->second >= right;
    }

    void removeRange(int left, int right) {
        auto it = intervals.upper_bound(left);
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second > left) {
                // Determine if we need to split the previous interval or just trim right
                int originalEnd = prev->second;
                prev->second = left; // Trim
                if (originalEnd > right) {
                    intervals[right] = originalEnd; // Split part
                    return; 
                }
            }
        }

        while (it != intervals.end() && it->first < right) {
            if (it->second <= right) {
                // Fully covered, remove
                it = intervals.erase(it);
            } else {
                // Partially covered, trim left
                int end = it->second;
                intervals.erase(it);
                intervals[right] = end;
                break;
            }
        }
    }
};
```

---

### 2. Design In-Memory File System
**Mechanism:** Support `ls`, `mkdir`, `addContent`, `readContent`.
**Architecture:** A Trie-like tree structure, but nodes are Directories or Files.
**Key Challenge:** Clean separation of File vs Directory logic.

**Implementation Strategy:**
*   **Struct:** `Node` contains `bool isFile`, `string content`, and `map<string, Node*> children`.
*   **Map:** Using `std::map` automatically keeps the `ls` output sorted lexicographically (a common requirement).
*   **Traversal:** A helper function `findNode(path)` splits the string by `/` and walks the tree.

```cpp
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <algorithm>

class FileSystem {
    struct Node {
        bool isFile = false;
        std::string content = "";
        std::map<std::string, Node*> children;
    };
    
    Node* root;

    std::vector<std::string> split(const std::string& path) {
        std::vector<std::string> parts;
        std::stringstream ss(path);
        std::string item;
        while (std::getline(ss, item, '/')) {
            if (!item.empty()) parts.push_back(item);
        }
        return parts;
    }

public:
    FileSystem() {
        root = new Node();
    }

    std::vector<std::string> ls(std::string path) {
        auto parts = split(path);
        Node* curr = root;
        for (const auto& part : parts) curr = curr->children[part];

        if (curr->isFile) return {parts.back()};
        
        std::vector<std::string> res;
        for (const auto& pair : curr->children) res.push_back(pair.first);
        return res;
    }

    void mkdir(std::string path) {
        auto parts = split(path);
        Node* curr = root;
        for (const auto& part : parts) {
            if (!curr->children.count(part)) curr->children[part] = new Node();
            curr = curr->children[part];
        }
    }

    void addContentToFile(std::string filePath, std::string content) {
        auto parts = split(filePath);
        Node* curr = root;
        for (const auto& part : parts) {
            if (!curr->children.count(part)) curr->children[part] = new Node();
            curr = curr->children[part];
        }
        curr->isFile = true;
        curr->content += content;
    }
};
```

---

### 3. Dinner Plate Stacks (Infinite Stacks with PopAtStack)
**Mechanism:** You have an infinite row of stacks. `push` goes to the leftmost non-full stack. `pop` comes from the rightmost non-empty stack. `popAtStack(index)` pops from a specific stack.
**Real-world Analogy:** Warehouse shelving.

**Implementation Strategy:**
*   **Container:** `vector<stack<int>>` stores the actual data.
*   **Availability Tracker:** `set<int> available` (Min-Heap behavior) stores indices of stacks that have space.
*   **Efficiency:**
    *   `push`: `*available.begin()` gives the leftmost index. O(\log N).
    *   `pop`: `vector.back()`. O(1).
    *   `popAtStack`: Direct access. Add index to `available` set since it now has space. O(\log N).

```cpp
#include <vector>
#include <stack>
#include <set>

class DinnerPlates {
    int capacity;
    std::vector<std::stack<int>> stacks;
    std::set<int> available; // Indices of non-full stacks

public:
    DinnerPlates(int capacity) : capacity(capacity) {}

    void push(int val) {
        if (available.empty()) {
            // No holes, create new stack
            available.insert(stacks.size());
            stacks.push_back({});
        }

        int idx = *available.begin(); // Leftmost available
        stacks[idx].push(val);

        if (stacks[idx].size() == capacity) {
            available.erase(idx); // Full now
        }
    }

    int pop() {
        // Remove empty stacks from the back
        while (!stacks.empty() && stacks.back().empty()) {
            // Also remove from available set if it was there
            // (Wait, if it's empty, it MUST be in available, but we are deleting the stack entirely)
            available.erase(stacks.size() - 1);
            stacks.pop_back();
        }
        
        if (stacks.empty()) return -1;
        return popAtStack(stacks.size() - 1);
    }

    int popAtStack(int index) {
        if (index >= stacks.size() || stacks[index].empty()) return -1;

        int val = stacks[index].top();
        stacks[index].pop();
        
        // Since we popped, this stack definitely has space now
        available.insert(index);
        
        return val;
    }
};
```

---

### 4. Design Text Editor (Cursor Management)
**Mechanism:** `addText(text)`, `deleteText(k)`, `cursorLeft(k)`, `cursorRight(k)`.
**Architecture:** The "Two-Stack" approach (often called a Gap Buffer concept).
*   **Left Stack:** Stores characters to the left of the cursor.
*   **Right Stack:** Stores characters to the right of the cursor.
*   **Movement:** Moving left means popping from Left Stack and pushing to Right Stack.

**C++11 Optimization:**
Instead of `std::stack` (which is hard to print/iterate for result), use `std::string` or `std::deque` acting as stacks. `string` is contiguous and better for the "return last 10 chars" requirement common in this problem.

```cpp
#include <string>
#include <algorithm>
#include <deque>

class TextEditor {
    std::deque<char> left;  // Chars to left of cursor
    std::deque<char> right; // Chars to right of cursor (reversed logic or simply push_front)

public:
    void addText(std::string text) {
        for (char c : text) left.push_back(c);
    }

    int deleteText(int k) {
        int count = 0;
        while (k > 0 && !left.empty()) {
            left.pop_back();
            k--;
            count++;
        }
        return count;
    }

    std::string cursorLeft(int k) {
        while (k > 0 && !left.empty()) {
            right.push_front(left.back());
            left.pop_back();
            k--;
        }
        return getPreview();
    }

    std::string cursorRight(int k) {
        while (k > 0 && !right.empty()) {
            left.push_back(right.front());
            right.pop_front();
            k--;
        }
        return getPreview();
    }

    std::string getPreview() {
        // Return last 10 chars from left
        std::string res = "";
        int count = 10;
        auto it = left.rbegin();
        while (count > 0 && it != left.rend()) {
            res += *it;
            it++;
            count--;
        }
        std::reverse(res.begin(), res.end());
        return res;
    }
};
```

---

### 5. Leaderboard / Rank System (Order Statistic Tree)
**Mechanism:** `addScore(player, score)`, `getRank(score)`, `getScoreAtIndex(k)`.
**Challenge:** STL `std::set` / `std::map` does **not** support "get index of element" or "get element at index" in O(\log N). `std::distance` is O(N).
**Solution:**
1.  **Ideal (Production):** Policy Based Data Structure (PBDS) in GCC, or Augmenting a BST (store subtree size).
2.  **Interview (Standard STL):** We cannot achieve pure O(\log N) for both `add` and `getRank` using only `std::set`.
    *   **Alternative:** Use `std::vector` + `std::sort` (O(N \log N)) or `Fenwick Tree` (if scores are integers in reasonable range).
    *   **Wait, we can approximate:** If specific rank isn't required, but "Top K" is, we use `min-heap`.
    *   **Design Choice:** If the range of scores is small (e.g., 0-100), use `count[score]`.
    *   **Approximation for this exercise:** Let's implement a system that maintains a **Gap Ranking** using a Hash Map + `set` of scores.

**Scenario:** Design a system to get the K-th largest score in O(\log N) and update scores in O(\log N).
*This is technically impossible with standard C++ STL.*
However, we can design a **Tweet Counts** or **Rate Limiter** style system instead.

**Let's Pivot to:** **Design a Rate Limiter (Sliding Window Log)**
**Mechanism:** Allow `limit` requests in the last `window` seconds.
**Architecture:** `unordered_map<user, deque<timestamp>>`.
**Logic:**
1.  Get user's deque.
2.  Pop front while `timestamp < current - window`.
3.  Return `deque.size() < limit`.

```cpp
#include <unordered_map>
#include <deque>

class RateLimiter {
    std::unordered_map<int, std::deque<int>> userRequests;
    int timeWindow;
    int maxRequests;

public:
    RateLimiter(int window, int maxReq) : timeWindow(window), maxRequests(maxReq) {}

    bool shouldAllow(int userId, int timestamp) {
        std::deque<int>& q = userRequests[userId];

        // 1. Clean up old requests
        while (!q.empty() && q.front() <= timestamp - timeWindow) {
            q.pop_front();
        }

        // 2. Check capacity
        if (q.size() < maxRequests) {
            q.push_back(timestamp);
            return true;
        }

        return false;
    }
};
```

### Summary of New Problems

| Problem | Key Components | Complexity Constraint |
| :--- | :--- | :--- |
| **Range Module** | `std::map` (Interval Merging) | O(\log N) ops. |
| **File System** | Trie (`map` children) | O(L) where L is path length. |
| **Dinner Plates**| `vector<stack>` + `set` | Push O(\log N), Pop O(1). |
| **Text Editor** | `deque` (Two Stacks) | Cursor Move O(K), Insert O(1). |
| **Rate Limiter** | `map` + `deque` | Amortized O(1) (Clean up). |
