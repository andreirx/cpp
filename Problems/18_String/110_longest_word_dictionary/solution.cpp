/**
 * Longest Word in Dictionary - Trie + BFS
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * A word can be "built one character at a time" if every prefix exists.
 * In Trie terms: every node on the path must be marked as isEndOfWord.
 *
 * We use BFS to explore the Trie, but ONLY follow edges where the child
 * is also a complete word. This ensures we only consider valid "buildable" words.
 *
 * ============================================================================
 * ALGORITHM
 * ============================================================================
 *
 * 1. Build Trie from all words
 * 2. BFS from root, only queue children that are word ends
 * 3. Track longest word (lexicographically smallest on tie)
 * 4. Return best answer
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>

struct TrieNode {
    TrieNode* children[26];
    bool isEndOfWord;
    std::string word;  // Store the word at this node (if it's an end)

    TrieNode() : isEndOfWord(false), word("") {
        for (int i = 0; i < 26; ++i) {
            children[i] = nullptr;
        }
    }

    ~TrieNode() {
        for (int i = 0; i < 26; ++i) {
            delete children[i];
        }
    }
};

class Solution {
private:
    TrieNode* root;

    void buildTrie(const std::vector<std::string>& words) {
        for (const std::string& word : words) {
            TrieNode* node = root;
            for (char c : word) {
                int idx = c - 'a';
                if (node->children[idx] == nullptr) {
                    node->children[idx] = new TrieNode();
                }
                node = node->children[idx];
            }
            node->isEndOfWord = true;
            node->word = word;
        }
    }

public:
    Solution() {
        root = new TrieNode();
    }

    ~Solution() {
        delete root;
    }

    /**
     * Find longest word that can be built one character at a time.
     *
     * BFS approach:
     * - Start from root
     * - Only enqueue children that are complete words
     * - Track the longest word found
     *
     * Time: O(N × M) for building Trie and BFS
     * Space: O(N × M) for Trie storage
     */
    std::string longestWord(std::vector<std::string>& words) {
        std::cout << "=== BUILDING TRIE ===\n";
        buildTrie(words);

        std::cout << "\n=== BFS TRAVERSAL ===\n";
        std::cout << "Rule: Only follow children that are word ends\n\n";

        std::string result = "";

        // BFS queue: stores (node, current word built)
        std::queue<std::pair<TrieNode*, std::string>> q;

        // Start from root's children that are word ends
        for (int i = 0; i < 26; ++i) {
            if (root->children[i] != nullptr && root->children[i]->isEndOfWord) {
                char c = 'a' + i;
                std::string w(1, c);
                q.push({root->children[i], w});
                std::cout << "Starting BFS from: '" << c << "'\n";
            }
        }

        while (!q.empty()) {
            auto current = q.front();
            q.pop();

            TrieNode* node = current.first;
            std::string word = current.second;

            std::cout << "Processing: \"" << word << "\"\n";

            // Update result if this word is better
            // Better = longer, or same length but lexicographically smaller
            if (word.length() > result.length() ||
                (word.length() == result.length() && word < result)) {
                result = word;
                std::cout << "  New best: \"" << result << "\"\n";
            }

            // Explore children that are word ends
            for (int i = 0; i < 26; ++i) {
                if (node->children[i] != nullptr && node->children[i]->isEndOfWord) {
                    char c = 'a' + i;
                    std::string nextWord = word + c;
                    q.push({node->children[i], nextWord});
                    std::cout << "  Queuing child: \"" << nextWord << "\"\n";
                }
            }
        }

        return result;
    }

    void visualizeTrie() {
        std::cout << "=== TRIE STRUCTURE ===\n";
        std::cout << "[root]\n";
        visualizeHelper(root, "", true);
        std::cout << "\n";
    }

private:
    void visualizeHelper(TrieNode* node, const std::string& prefix, bool isRoot) {
        if (!isRoot && node->isEndOfWord) {
            // Print path to this node
        }

        for (int i = 0; i < 26; ++i) {
            if (node->children[i] != nullptr) {
                char c = 'a' + i;
                std::cout << prefix << "├── " << c;
                if (node->children[i]->isEndOfWord) {
                    std::cout << "*";
                }
                std::cout << "\n";
                visualizeHelper(node->children[i], prefix + "│   ", false);
            }
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  word1 word2 ... wordn\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<std::string> words(n);
    for (int i = 0; i < n; ++i) {
        fin >> words[i];
    }

    std::cout << "=== LONGEST WORD IN DICTIONARY ===\n";
    std::cout << "Input file: " << argv[1] << "\n";
    std::cout << "Words: [";
    for (int i = 0; i < n; ++i) {
        std::cout << "\"" << words[i] << "\"";
        if (i < n - 1) std::cout << ", ";
    }
    std::cout << "]\n\n";

    Solution sol;
    std::string result = sol.longestWord(words);

    std::cout << "\n=== FINAL RESULT ===\n";
    if (result.empty()) {
        std::cout << "No valid word found (return empty string)\n";
    } else {
        std::cout << "Longest buildable word: \"" << result << "\"\n";
        std::cout << "Length: " << result.length() << "\n";
    }

    return 0;
}
