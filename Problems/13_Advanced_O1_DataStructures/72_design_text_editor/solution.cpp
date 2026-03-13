/*******************************************************************************
 * PROBLEM 72: Design Text Editor
 *
 * CORE INSIGHT:
 * Model the text as TWO STACKS with a cursor between them. The left stack
 * holds characters BEFORE the cursor, the right stack holds characters AFTER
 * (in reverse order). All cursor operations become O(1) or O(k) stack ops.
 *
 * THE TWO-STACK CURSOR MODEL:
 *
 *   Text: "HELLO|WORLD"  (| is cursor)
 *
 *   Left stack:  ['H', 'E', 'L', 'L', 'O']  (top = 'O', closest to cursor)
 *   Right stack: ['D', 'L', 'R', 'O', 'W']  (top = 'W', closest to cursor)
 *
 * The right stack is REVERSED because we need O(1) access to the character
 * immediately after the cursor (which is 'W' in this example).
 *
 * OPERATIONS MAPPED TO STACK OPERATIONS:
 *
 * addText("abc"):
 *   Push 'a', 'b', 'c' to left stack in order
 *   Left becomes: [...existing, 'a', 'b', 'c']
 *   O(len(text))
 *
 * deleteText(k):
 *   Pop min(k, left.size()) from left stack
 *   O(k)
 *
 * cursorLeft(k):
 *   Pop from left, push to right (k times or until left empty)
 *   Character moves from "before cursor" to "after cursor"
 *   O(k)
 *
 * cursorRight(k):
 *   Pop from right, push to left (k times or until right empty)
 *   Character moves from "after cursor" to "before cursor"
 *   O(k)
 *
 * UNDER THE HOOD - Why Two Stacks Work:
 *
 * Stack property: O(1) access to most recent element (top).
 *
 * For a cursor in text:
 * - Need O(1) access to character just BEFORE cursor (for delete)
 * - Need O(1) access to character just AFTER cursor (for cursor right)
 *
 * Two stacks provide exactly this:
 * - Left stack top = character before cursor
 * - Right stack top = character after cursor
 *
 * ALTERNATIVE: Single string with index
 * - Insert/delete at middle: O(n) due to shifting
 * - Cursor move: O(1) just change index
 * - But our ops are delete-at-cursor (O(n)) and insert-at-cursor (O(n))
 *
 * Two stacks: All ops are O(k) where k is operation parameter, not string length.
 *
 * WHY STRING INSTEAD OF VECTOR<CHAR>:
 * Using std::string as the "stack" because:
 * - push_back/pop_back are O(1) amortized (like vector)
 * - Convenient substr() for returning last 10 characters
 * - Conversion to string is free
 *
 * RETURNING LAST 10 CHARACTERS:
 * After cursorLeft/cursorRight, return up to 10 chars before cursor.
 * These are the last 10 characters of the left stack.
 *   left.substr(max(0, left.size() - 10))
 *
 * COMPLEXITY:
 * - addText: O(len) where len = text length
 * - deleteText: O(k)
 * - cursorLeft: O(k)
 * - cursorRight: O(k)
 * - Space: O(total text length)
 *
 * ROPE DATA STRUCTURE:
 * For very large documents with many edits, a Rope (balanced binary tree of
 * strings) provides O(log n) insert/delete anywhere. Overkill for this problem
 * where cursor-local operations dominate.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

class TextEditor {
    std::string left;   // Characters to left of cursor (top = closest to cursor)
    std::string right;  // Characters to right of cursor (REVERSED, top = closest)

    // Return last 10 characters before cursor
    std::string last10() {
        int start = std::max(0, (int)left.size() - 10);
        return left.substr(start);
    }

    void printState() {
        std::cout << "  Text: \"";
        std::cout << left;
        std::cout << "|";  // Cursor position
        // Print right in reverse (correct order)
        for (int i = right.size() - 1; i >= 0; i--) {
            std::cout << right[i];
        }
        std::cout << "\"\n";
        std::cout << "  Left stack: [";
        for (size_t i = 0; i < left.size(); i++) {
            if (i > 0) std::cout << ",";
            std::cout << "'" << left[i] << "'";
        }
        std::cout << "]\n";
        std::cout << "  Right stack (reversed): [";
        for (size_t i = 0; i < right.size(); i++) {
            if (i > 0) std::cout << ",";
            std::cout << "'" << right[i] << "'";
        }
        std::cout << "]\n\n";
    }

public:
    TextEditor() {
        std::cout << "Created TextEditor\n\n";
    }

    void addText(const std::string& text) {
        std::cout << "ADD_TEXT(\"" << text << "\")\n";
        // Append all characters to left stack
        // They go after current cursor position
        left += text;
        std::cout << "  Added " << text.size() << " characters at cursor\n";
        printState();
    }

    int deleteText(int k) {
        std::cout << "DELETE_TEXT(" << k << ")\n";
        // Delete up to k characters BEFORE cursor
        // These are at the top of left stack
        int toDelete = std::min(k, (int)left.size());
        left.resize(left.size() - toDelete);
        std::cout << "  Deleted " << toDelete << " characters\n";
        printState();
        return toDelete;
    }

    std::string cursorLeft(int k) {
        std::cout << "CURSOR_LEFT(" << k << ")\n";
        int moved = 0;
        // Move characters from left stack to right stack
        // This moves cursor leftward
        while (k > 0 && !left.empty()) {
            // Character that was before cursor is now after cursor
            right.push_back(left.back());
            left.pop_back();
            k--;
            moved++;
        }
        std::string result = last10();
        std::cout << "  Moved " << moved << " positions left\n";
        std::cout << "  Last 10 chars: \"" << result << "\"\n";
        printState();
        return result;
    }

    std::string cursorRight(int k) {
        std::cout << "CURSOR_RIGHT(" << k << ")\n";
        int moved = 0;
        // Move characters from right stack to left stack
        // This moves cursor rightward
        while (k > 0 && !right.empty()) {
            // Character that was after cursor is now before cursor
            left.push_back(right.back());
            right.pop_back();
            k--;
            moved++;
        }
        std::string result = last10();
        std::cout << "  Moved " << moved << " positions right\n";
        std::cout << "  Last 10 chars: \"" << result << "\"\n";
        printState();
        return result;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    TextEditor editor;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string op;
        iss >> op;

        if (op == "add") {
            std::string text;
            iss >> text;
            editor.addText(text);
        } else if (op == "delete") {
            int k;
            iss >> k;
            int result = editor.deleteText(k);
            std::cout << "  Returned: " << result << "\n\n";
        } else if (op == "left") {
            int k;
            iss >> k;
            std::string result = editor.cursorLeft(k);
            std::cout << "  Returned: \"" << result << "\"\n\n";
        } else if (op == "right") {
            int k;
            iss >> k;
            std::string result = editor.cursorRight(k);
            std::cout << "  Returned: \"" << result << "\"\n\n";
        }
    }

    return 0;
}
