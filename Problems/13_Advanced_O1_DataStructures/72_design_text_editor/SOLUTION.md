# Design Text Editor - Solution

## The Core Insight

**Two-Stack Model**: Left stack holds characters before cursor, right stack holds characters after cursor (reversed).

```
Text: "hello|world"
left:  ['h','e','l','l','o']  ← cursor at top
right: ['d','l','r','o','w']  ← 'w' is next char
```

## Operations

### AddText(text)

```
for each char in text:
  left.push(char)
```

### DeleteText(k)

```
count = 0
while k > 0 and left not empty:
  left.pop()
  k--
  count++
return count
```

### CursorLeft(k)

```
while k > 0 and left not empty:
  right.push(left.top())
  left.pop()
  k--
return last10CharsBeforeCursor()
```

### CursorRight(k)

```
while k > 0 and right not empty:
  left.push(right.top())
  right.pop()
  k--
return last10CharsBeforeCursor()
```

### last10CharsBeforeCursor()

```
return last 10 characters from left stack
```

## Complexity Analysis

**AddText: O(len)** where len = text length

**DeleteText: O(k)**

**CursorLeft: O(k)**

**CursorRight: O(k)**

**Space: O(total characters)**

## C++ Implementation

```cpp
class TextEditor {
    string left, right;  // Using string as stack

    string last10() {
        int start = max(0, (int)left.size() - 10);
        return left.substr(start);
    }

public:
    void addText(const string& text) {
        left += text;
    }

    int deleteText(int k) {
        int toDelete = min(k, (int)left.size());
        left.resize(left.size() - toDelete);
        return toDelete;
    }

    string cursorLeft(int k) {
        while (k > 0 && !left.empty()) {
            right.push_back(left.back());
            left.pop_back();
            k--;
        }
        return last10();
    }

    string cursorRight(int k) {
        while (k > 0 && !right.empty()) {
            left.push_back(right.back());
            right.pop_back();
            k--;
        }
        return last10();
    }
};
```

## Walkthrough Example

```
addText("leetcode")
left = "leetcode", right = ""

deleteText(4)
left = "leet", right = ""
returns 4

addText("practice")
left = "leetpractice", right = ""

cursorLeft(8)
Move 8 chars: left = "leet", right = "ecitcarp"
returns "leet"

cursorRight(6)
Move 6: left = "leetpracti", right = "ec"
returns "leetpracti" (last 10)
```

## Why Two Stacks?

Operations at cursor are O(1) per character:
- Insert: push to left
- Delete: pop from left
- Move: transfer between stacks

With a single string:
- Insert at middle: O(n)
- Delete at middle: O(n)

## Key Insight: String as Stack

In C++, `std::string` supports:
- `push_back()`: O(1) amortized
- `pop_back()`: O(1)
- `back()`: O(1)
- `substr()`: O(length)

More efficient than `std::stack<char>` for getting last 10 chars.

## Alternative Data Structures

For very large texts with many edits:
- **Gap Buffer**: Array with gap at cursor
- **Rope**: Tree of strings
- **Piece Table**: References to original + edits

Two-stack is optimal for interview scope.

---

# TECH LEAD ESCALATION

## The Interview Trap: String Reallocation

**Problem: String resize triggers reallocation**

```cpp
string left;
left += text;  // May reallocate if capacity exceeded
```

**Under the hood:**
```cpp
// When left.size() + text.size() > left.capacity():
// 1. Allocate new buffer (typically 2× current capacity)
// 2. Copy existing content to new buffer
// 3. Append new text
// 4. Free old buffer
```

**Amortized O(1) per character, but:**
- Memory spike during reallocation
- Temporary 2× memory usage
- Copy cost for large strings

**Production optimization: Pre-reserve**

```cpp
TextEditor(int expectedSize = 10000) {
    left.reserve(expectedSize);
    right.reserve(expectedSize);
}
```

## Memory Layout: Gap Buffer Alternative

**Two-stack model:**
```
left:  "hello"     → heap allocation
right: "dlrow"     → separate heap allocation

Cursor movement: pop from one, push to other
```

**Gap buffer (real editors use this):**
```
Single array: [h][e][l][l][o][_][_][_][_][_][w][o][r][l][d]
                          ↑ gap start      ↑ gap end
                          (cursor here)
```

```cpp
class GapBuffer {
    vector<char> buffer;
    int gapStart, gapEnd;

    void addText(const string& text) {
        ensureGapSize(text.size());
        for (char c : text) {
            buffer[gapStart++] = c;
        }
    }

    void cursorLeft(int k) {
        while (k-- > 0 && gapStart > 0) {
            buffer[--gapEnd] = buffer[--gapStart];
        }
    }
};
```

**Why gap buffer wins for real editors:**
- Single contiguous allocation
- Fast sequential typing (just fill gap)
- Cursor movement: swap chars across gap
- Display rendering can use single memcpy for visible portion

## Thread Safety Escalation

Text editors are typically single-threaded (one cursor). But collaborative editing...

### Level 1: Single Mutex
```cpp
class ConcurrentTextEditor {
    std::mutex mtx;
    TextEditor editor;
};
```

### Level 2: Operational Transformation (OT)

For collaborative editing (Collaborative editing style):
```cpp
struct Operation {
    enum Type { INSERT, DELETE, CURSOR_MOVE };
    Type type;
    int position;
    string text;
};

class CollaborativeEditor {
    // Transform concurrent operations to maintain consistency
    Operation transform(Operation local, Operation remote) {
        if (remote.type == INSERT && remote.position <= local.position) {
            // Remote inserted before us, shift our position
            local.position += remote.text.size();
        }
        // ... more transformation rules
        return local;
    }
};
```

### Level 3: CRDT (Conflict-free Replicated Data Types)

```cpp
class CRDTTextEditor {
    // Each character has unique ID: (siteId, sequenceNum)
    // Inserts between IDs, never at positions
    // Deletes mark as tombstone, don't remove

    struct Char {
        char value;
        pair<int, int> id;
        bool deleted;
        pair<int, int> leftId, rightId;  // Logical neighbors
    };
};
```

CRDTs allow offline editing with guaranteed convergence.

## Interview Discussion Points

**Q: "How to support undo/redo?"**

```cpp
class TextEditorWithUndo {
    string left, right;
    stack<Operation> undoStack;
    stack<Operation> redoStack;

    void addText(const string& text) {
        undoStack.push({DELETE, text.size()});  // Undo = delete added text
        redoStack = {};  // Clear redo on new action
        left += text;
    }

    void undo() {
        if (undoStack.empty()) return;
        Operation op = undoStack.top();
        undoStack.pop();
        // Apply reverse operation
        redoStack.push(reverseOp(op));
    }
};
```

**Q: "How to support selection (highlight text)?"**

```cpp
class TextEditorWithSelection {
    string left, right;
    int selectionStart = -1;  // -1 = no selection

    void setSelection(int start, int end) {
        // Move cursor to end
        // Remember start
        selectionStart = start;
    }

    void deleteSelection() {
        if (selectionStart < 0) return;
        // Delete from selectionStart to cursor
    }
};
```

**Q: "How to support find/replace?"**

```cpp
int find(const string& needle) {
    // Search in left (reverse) and right
    string full = left + string(right.rbegin(), right.rend());
    return full.find(needle);
}

void replaceAll(const string& needle, const string& replacement) {
    string full = left + string(right.rbegin(), right.rend());
    // Standard string replace
    // Reset left/right with cursor at end
}
```

O(n) for full reconstruction. Real editors use more sophisticated indexing.

**Q: "Comparison with Rope data structure?"**

| Aspect | Two-Stack | Rope |
|--------|-----------|------|
| Insert at cursor | O(k) | O(log n + k) |
| Delete at cursor | O(k) | O(log n + k) |
| Cursor move | O(k) | O(log n) |
| Index access | O(n) rebuild | O(log n) |
| Memory | 2 strings | Tree of strings |
| Implementation | Simple | Complex |

Rope is better for very large documents with frequent random access. Two-stack is optimal for sequential typing with occasional cursor movement.
