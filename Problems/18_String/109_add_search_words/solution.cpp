/**
 * Add and Search Word - Trie with Wildcard DFS
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Standard Trie gives O(m) lookup for exact matches. The wildcard '.' requires
 * exploring ALL branches at that position. This transforms lookup from a single
 * path to a DFS tree exploration.
 *
 * Key observation: With at most 3 dots (constraint), we explore at most
 * 26^3 = 17,576 paths, which is acceptable.
 *
 * ============================================================================
 * UNDER THE HOOD: Trie Memory Layout
 * ============================================================================
 *
 * Each TrieNode:
 *   ┌─────────────────────────────────────┐
 *   │ children[26] (26 pointers)          │
 *   │ isEndOfWord (bool)                  │
 *   └─────────────────────────────────────┘
 *
 * On 64-bit system: 26 × 8 bytes + padding ≈ 216 bytes per node
 *
 * For "bad", "dad", "mad":
 *
 *        [root]
 *       /  |  \
 *     [b] [d] [m]    ← children['b'-'a'], children['d'-'a'], children['m'-'a']
 *      |   |   |
 *     [a] [a] [a]
 *      |   |   |
 *     [d*][d*][d*]   ← isEndOfWord = true
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

/**
 * TrieNode structure
 *
 * Using raw array for children instead of map/unordered_map because:
 * 1. Fixed alphabet size (26 lowercase letters)
 * 2. O(1) child access vs O(1) average for hash
 * 3. Better cache locality for traversal
 * 4. Simpler wildcard iteration (just loop 0-25)
 */
struct TrieNode {
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {
        // Initialize all children to nullptr
        for (int i = 0; i < 26; ++i) {
            children[i] = nullptr;
        }
    }

    ~TrieNode() {
        // Recursive deletion of all children
        for (int i = 0; i < 26; ++i) {
            delete children[i];
        }
    }
};

class WordDictionary {
private:
    TrieNode* root;

    /**
     * DFS search with wildcard support
     *
     * Parameters:
     *   node  - Current TrieNode
     *   word  - The search word
     *   index - Current position in word
     *
     * Returns: true if match found from this node onwards
     */
    bool searchDFS(TrieNode* node, const std::string& word, int index) {
        // Base case: consumed entire word
        if (index == static_cast<int>(word.length())) {
            return node->isEndOfWord;
        }

        char c = word[index];

        if (c == '.') {
            // Wildcard: try ALL children
            // This is the key difference from standard Trie search
            std::cout << "    [DFS] At index " << index << ": wildcard '.', trying all children\n";

            for (int i = 0; i < 26; ++i) {
                if (node->children[i] != nullptr) {
                    std::cout << "    [DFS] Trying child '" << static_cast<char>('a' + i) << "'\n";
                    if (searchDFS(node->children[i], word, index + 1)) {
                        return true;  // Found a match, early return
                    }
                }
            }
            return false;  // No child led to a match
        } else {
            // Normal character: follow specific child
            int childIndex = c - 'a';
            std::cout << "    [DFS] At index " << index << ": char '" << c << "'\n";

            if (node->children[childIndex] == nullptr) {
                std::cout << "    [DFS] No child for '" << c << "', returning false\n";
                return false;
            }
            return searchDFS(node->children[childIndex], word, index + 1);
        }
    }

public:
    WordDictionary() {
        root = new TrieNode();
    }

    ~WordDictionary() {
        delete root;  // Triggers recursive deletion
    }

    /**
     * Add a word to the dictionary
     *
     * Standard Trie insertion:
     * - Traverse/create path for each character
     * - Mark final node as word end
     *
     * Time: O(m) where m = word length
     * Space: O(m) for new nodes in worst case
     */
    void addWord(const std::string& word) {
        std::cout << "addWord(\"" << word << "\")\n";

        TrieNode* current = root;

        for (char c : word) {
            int index = c - 'a';

            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
                std::cout << "  Created node for '" << c << "'\n";
            } else {
                std::cout << "  Node for '" << c << "' exists\n";
            }

            current = current->children[index];
        }

        current->isEndOfWord = true;
        std::cout << "  Marked end of word\n\n";
    }

    /**
     * Search for a word (supports '.' wildcard)
     *
     * Launches DFS from root.
     *
     * Time: O(26^d × m) where d = number of dots
     * Space: O(m) for recursion stack
     */
    bool search(const std::string& word) {
        std::cout << "search(\"" << word << "\")\n";
        bool result = searchDFS(root, word, 0);
        std::cout << "  Result: " << (result ? "true" : "false") << "\n\n";
        return result;
    }

    /**
     * Print Trie structure for debugging
     */
    void printTrie(TrieNode* node, std::string prefix, int depth = 0) {
        std::string indent(depth * 2, ' ');

        if (node->isEndOfWord) {
            std::cout << indent << "[" << (prefix.empty() ? "root" : prefix) << "*]\n";
        }

        for (int i = 0; i < 26; ++i) {
            if (node->children[i] != nullptr) {
                char c = 'a' + i;
                if (depth == 0) {
                    std::cout << indent << "├── " << c;
                    if (node->children[i]->isEndOfWord) std::cout << "*";
                    std::cout << "\n";
                }
                printTrie(node->children[i], prefix + c, depth + 1);
            }
        }
    }

    void visualize() {
        std::cout << "=== TRIE STRUCTURE ===\n";
        std::cout << "[root]\n";
        for (int i = 0; i < 26; ++i) {
            if (root->children[i] != nullptr) {
                visualizeHelper(root->children[i], std::string(1, 'a' + i), "");
            }
        }
        std::cout << "\n";
    }

private:
    void visualizeHelper(TrieNode* node, const std::string& chr, const std::string& prefix) {
        std::cout << prefix << "├── " << chr;
        if (node->isEndOfWord) std::cout << " [END]";
        std::cout << "\n";

        std::string childPrefix = prefix + "│   ";
        bool hasChild = false;
        for (int i = 0; i < 26; ++i) {
            if (node->children[i] != nullptr) {
                hasChild = true;
            }
        }

        for (int i = 0; i < 26; ++i) {
            if (node->children[i] != nullptr) {
                visualizeHelper(node->children[i], std::string(1, 'a' + i), childPrefix);
            }
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n (number of operations)\n";
        std::cerr << "  operation1 [arg]\n";
        std::cerr << "  operation2 [arg]\n";
        std::cerr << "  ...\n";
        std::cerr << "Operations: addWord <word>, search <word>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== ADD AND SEARCH WORD ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    WordDictionary dict;

    int n;
    fin >> n;

    std::vector<std::string> searchResults;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "addWord") {
            std::string word;
            fin >> word;
            dict.addWord(word);
        } else if (op == "search") {
            std::string word;
            fin >> word;
            bool result = dict.search(word);
            searchResults.push_back(word + " -> " + (result ? "true" : "false"));
        } else if (op == "visualize") {
            dict.visualize();
        }
    }

    std::cout << "=== FINAL TRIE ===\n";
    dict.visualize();

    std::cout << "=== SEARCH RESULTS ===\n";
    for (const auto& r : searchResults) {
        std::cout << r << "\n";
    }

    return 0;
}
