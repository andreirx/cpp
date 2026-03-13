# Design Text Editor - Patterns

## Pattern Category
**Two-Stack Cursor Model**

## Core Pattern: Dual Stack Representation

```
Text: "hello|world"  (cursor shown as |)

left_stack:  ['h','e','l','l','o']  <- cursor is at top
right_stack: ['d','l','r','o','w']  <- reversed, 'w' is next char
```

### Data Structure

```cpp
class TextEditor {
    std::string left;   // Can use string as stack (push_back/pop_back)
    std::string right;  // Stored reversed
};
```

## Pattern: Stack-as-String Optimization

In C++, `std::string` is more efficient than `std::stack<char>`:
- `push_back()` and `pop_back()` are O(1) amortized
- `substr()` for getting last 10 chars
- Contiguous memory = cache friendly

```cpp
void addText(const std::string& text) {
    left += text;  // Append directly
}

int deleteText(int k) {
    int toDelete = std::min(k, (int)left.size());
    left.resize(left.size() - toDelete);
    return toDelete;
}
```

## Pattern: Cursor Movement = Element Transfer

```cpp
std::string cursorLeft(int k) {
    while (k > 0 && !left.empty()) {
        right.push_back(left.back());
        left.pop_back();
        k--;
    }
    return last10();
}

std::string cursorRight(int k) {
    while (k > 0 && !right.empty()) {
        left.push_back(right.back());
        right.pop_back();
        k--;
    }
    return last10();
}
```

## Pattern: Bounded Suffix Extraction

```cpp
std::string last10() {
    int start = std::max(0, (int)left.size() - 10);
    return left.substr(start);
}
```

## Detection Signals

1. **Cursor semantics**: "left of cursor", "right of cursor"
2. **Insert/delete at position**: Not at ends
3. **Navigation operations**: Move left/right
4. **Bounded output**: "return last N characters"

## Why Two Stacks?

| Operation | Single String | Two Stacks |
|-----------|--------------|------------|
| Add at cursor | O(n) | O(len) |
| Delete at cursor | O(n) | O(k) |
| Move cursor | O(1) | O(k) |

Trade-off: cursor movement becomes O(k) but insert/delete become O(1) at cursor.

## Interview Variations

### Variation 1: Add undo/redo
```cpp
std::stack<std::pair<std::string, std::string>> undoStack;
// Save (left, right) before each operation
```

### Variation 2: Selection support
```cpp
int selectionStart;
int selectionEnd;
// Track selection range, delete replaces selection
```

### Variation 3: Find/replace
```cpp
bool find(const std::string& pattern);
void replace(const std::string& pattern, const std::string& replacement);
```

## Common Mistakes

1. **Off-by-one in bounds**: Deleting more than exists
2. **Reversed right stack**: Forgetting characters are reversed
3. **Empty stack checks**: Moving when no characters to move
4. **Return value confusion**: Last 10 vs first 10

## Mental Model

Think of a **typewriter with paper tape**:
- Left side: what you've typed (visible)
- Right side: paper yet to come under (reversed because it scrolls through)
- Cursor: the typing position
- Backspace: remove from left
- Move: scroll the paper

## Real Editor Implementation

```
VSCode, Vim, Emacs use more sophisticated structures:
- Gap Buffer: Single array with gap at cursor
- Rope: Tree of strings for huge files
- Piece Table: References to original + edits

Two-stack is optimal for interview scope.
```
