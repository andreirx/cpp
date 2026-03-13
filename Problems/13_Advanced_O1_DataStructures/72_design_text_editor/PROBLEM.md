# Design Text Editor

## Problem Statement
Design a text editor with a cursor that supports:

- **addText(text)**: Add text at cursor position, cursor moves to end of added text
- **deleteText(k)**: Delete k characters to the LEFT of cursor, return count deleted
- **cursorLeft(k)**: Move cursor k positions left, return last 10 chars to left of cursor
- **cursorRight(k)**: Move cursor k positions right, return last 10 chars to left of cursor

## Constraints
- 1 <= text.length, k <= 40
- text consists of lowercase English letters
- Up to 2 * 10^4 operations
- Cursor starts at position 0 (empty text)

## Examples

### Example 1
```
addText("leetcode")    // "leetcode|"
deleteText(4)          // "leet|", returns 4
addText("practice")    // "leetpractice|"
cursorRight(3)         // "leetpractice|" (no move, at end), returns "practice"
cursorLeft(8)          // "leet|practice", returns "leet"
deleteText(10)         // "|practice", returns 4
cursorLeft(2)          // "|practice", returns ""
cursorRight(6)         // "practi|ce", returns "practi"
```

## Key Insights

1. **Two-Stack Model**: Classic text editor implementation
   - Left stack: characters to left of cursor
   - Right stack: characters to right of cursor (reversed)

2. **O(1) Operations at Cursor**: Push/pop from stack tops

3. **Transfer Between Stacks**: Moving cursor = transferring elements

4. **Bounded Output**: Only need last 10 characters for return value

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| addText | O(len) | O(len) |
| deleteText | O(k) | O(1) |
| cursorLeft | O(k) | O(1) |
| cursorRight | O(k) | O(1) |

## Alternative: Rope Data Structure

For large texts with frequent edits in middle:
- Tree-based string representation
- O(log n) for most operations
- Overkill for this problem but used in real editors

## Related Problems
- Min Stack - Stack with auxiliary tracking
- Design Browser History - Forward/backward navigation
- Implement Queue using Stacks - Two-stack pattern
