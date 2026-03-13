/*******************************************************************************
 * IMPLEMENT TRIE (PREFIX TREE)
 * LeetCode 208 - Medium
 * Relevant to search/autocomplete systems
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * A Trie (prefix tree) is a tree structure where:
 * - Each NODE represents a character position in words
 * - Each EDGE represents a character transition
 * - PATHS from root to nodes spell out prefixes
 * - Nodes marked as "end of word" complete actual dictionary words
 *
 * Example: Trie containing {"apple", "app", "apt"}
 *
 *              (root)
 *                |
 *               'a'
 *                |
 *               'p'
 *              /   \
 *            'p'*   't'*      (* = isEnd for "app" and "apt")
 *             |
 *            'l'
 *             |
 *            'e'*             (* = isEnd for "apple")
 *
 * ==============================================================================
 * UNDER THE HOOD: TrieNode Structure
 * ==============================================================================
 *
 * TWO DESIGN CHOICES for children:
 *
 * 1. FIXED ARRAY (used here): children[26] for lowercase letters
 *    - children[i] points to node for character ('a' + i)
 *    - children[0] = 'a', children[1] = 'b', ..., children[25] = 'z'
 *
 *    Memory: 26 pointers per node = 208 bytes (64-bit) per node
 *    Access: O(1) direct indexing via (char - 'a')
 *    Use when: alphabet is small and fixed (lowercase letters)
 *
 * 2. HASH MAP: unordered_map<char, TrieNode*>
 *    Memory: Only stores existing children (sparse)
 *    Access: O(1) average, O(n) worst case
 *    Use when: large alphabet (Unicode) or sparse data
 *
 * The isEndOfWord flag is CRITICAL:
 * - Without it, we cannot distinguish "app" (word) from "app" (prefix of "apple")
 * - search("app") returns true only if isEnd is set at 'p'
 * - startsWith("app") returns true regardless of isEnd
 *
 * ==============================================================================
 * WHY O(m) OPERATIONS (m = word length)
 * ==============================================================================
 *
 * INSERT: Traverse m characters, create nodes as needed
 *   - Each character: O(1) array index lookup + possible O(1) allocation
 *   - Total: O(m) time, O(m) space worst case (new branch)
 *
 * SEARCH: Traverse m characters, check isEnd at final node
 *   - Each character: O(1) array index lookup
 *   - Total: O(m) time, O(1) space
 *
 * STARTS_WITH: Same as search but ignore isEnd
 *   - Total: O(m) time, O(1) space
 *
 * COMPARISON TO OTHER STRUCTURES:
 *   Hash Set: O(m) average for all operations, but O(m*n) for prefix queries
 *   Trie:     O(m) for all operations including prefix queries
 *   BST:      O(m * log n) where n = number of words
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:
 *   - insert:     O(m) where m = word length
 *   - search:     O(m)
 *   - startsWith: O(m)
 *
 * Space:
 *   - Total: O(ALPHABET_SIZE * m * n) worst case
 *   - n = number of words, m = average word length
 *   - In practice: much less due to shared prefixes
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. Autocomplete: startsWith + collect all words in subtree
 * 2. Spell checker: search + suggest similar words
 * 3. Word games: constrained search (Boggle, Word Search II)
 * 4. IP routing: longest prefix matching
 * 5. Compression: shared prefixes save space
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

class TrieNode {
public:
    // Fixed array for 26 lowercase letters
    // children[i] corresponds to character ('a' + i)
    // nullptr means no word passes through this character at this position
    TrieNode* children[26];

    // Marks end of a complete word
    // Critical: distinguishes "app" (word) from "app" (prefix of "apple")
    bool isEnd;

    TrieNode() : isEnd(false) {
        // Initialize all children to nullptr
        // O(26) = O(1) constant time initialization
        for (int i = 0; i < 26; ++i) children[i] = nullptr;
    }
};

class Trie {
private:
    TrieNode* root;

    void printTrie(TrieNode* node, std::string prefix, int depth) {
        if (!node) return;

        std::string indent(depth * 2, ' ');

        if (node->isEnd) {
            std::cout << indent << "[\"" << prefix << "\"] (complete word)\n";
        }

        for (int i = 0; i < 26; ++i) {
            if (node->children[i]) {
                char c = 'a' + i;
                std::cout << indent << "|- '" << c << "'\n";
                printTrie(node->children[i], prefix + c, depth + 1);
            }
        }
    }

public:
    // Root node represents empty prefix ""
    // All words branch from root
    Trie() : root(new TrieNode()) {}

    // Insert word into trie - O(m) where m = word.length()
    void insert(const std::string& word) {
        std::cout << "insert(\"" << word << "\")\n";
        TrieNode* node = root;

        // Traverse/create path for each character
        for (char c : word) {
            // Convert character to array index: 'a'->0, 'b'->1, ..., 'z'->25
            int idx = c - 'a';
            std::cout << "  '" << c << "': ";

            // Create node if path doesn't exist
            if (!node->children[idx]) {
                node->children[idx] = new TrieNode();
                std::cout << "create new node\n";
            } else {
                std::cout << "exists\n";
            }

            // Move to child node
            node = node->children[idx];
        }

        // Mark final node as end of word
        // Without this, we couldn't distinguish "app" from prefix of "apple"
        node->isEnd = true;
        std::cout << "  Mark end of word\n\n";
    }

    // Search for exact word - O(m)
    bool search(const std::string& word) {
        std::cout << "search(\"" << word << "\"): ";
        TrieNode* node = root;

        // Traverse path for each character
        for (char c : word) {
            int idx = c - 'a';

            // Path doesn't exist - word not in trie
            if (!node->children[idx]) {
                std::cout << "'" << c << "' not found -> FALSE\n";
                return false;
            }
            node = node->children[idx];
        }

        // Path exists, but is it a complete word?
        // "app" exists as path in trie containing "apple"
        // But search("app") should return true ONLY if "app" was inserted
        if (node->isEnd) {
            std::cout << "found complete word -> TRUE\n";
        } else {
            std::cout << "prefix only, not complete word -> FALSE\n";
        }
        return node->isEnd;
    }

    // Check if any word starts with prefix - O(m)
    bool startsWith(const std::string& prefix) {
        std::cout << "startsWith(\"" << prefix << "\"): ";
        TrieNode* node = root;

        // Traverse path for each character
        for (char c : prefix) {
            int idx = c - 'a';

            // Path doesn't exist
            if (!node->children[idx]) {
                std::cout << "'" << c << "' not found -> FALSE\n";
                return false;
            }
            node = node->children[idx];
        }

        // Path exists - at least one word has this prefix
        // We don't care about isEnd here
        std::cout << "prefix exists -> TRUE\n";
        return true;
    }

    void print() {
        std::cout << "\nTrie structure:\n";
        std::cout << "(root)\n";
        printTrie(root, "", 1);
        std::cout << "\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== IMPLEMENT TRIE ===\n\n";

    Trie trie;

    for (int i = 0; i < n; ++i) {
        std::string op, word;
        fin >> op >> word;

        if (op == "insert") {
            trie.insert(word);
            trie.print();
        } else if (op == "search") {
            trie.search(word);
            std::cout << "\n";
        } else if (op == "startsWith") {
            trie.startsWith(word);
            std::cout << "\n";
        }
    }

    std::cout << "=== OPERATIONS COMPLETE ===\n";
    return 0;
}
