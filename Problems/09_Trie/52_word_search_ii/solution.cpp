/*******************************************************************************
 * WORD SEARCH II - DFS + TRIE
 * LeetCode 212 - Hard
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Naive approach: For each word, do DFS on board = O(words * m * n * 4^L)
 *
 * Optimized: Build Trie from all words, then single DFS guided by Trie
 * - Trie enables simultaneous search for ALL words
 * - DFS path corresponds to Trie traversal
 * - If Trie path doesn't exist, prune immediately
 *
 * Key realization: Trie is a "search accelerator"
 * - Instead of asking "does this path match word1? word2? word3? ..."
 * - We ask "does this path exist in Trie?" (single O(1) lookup)
 *
 * ==============================================================================
 * UNDER THE HOOD: Trie Node Design for Word Search
 * ==============================================================================
 *
 * Standard Trie uses: bool isEnd
 * Here we use:        string word (empty or complete word)
 *
 * Why store complete word instead of just isEnd?
 * - When we find a word during DFS, we need to return it
 * - With isEnd, we'd need to reconstruct word from path
 * - With stored word, we just grab it: result.push_back(node->word)
 *
 * TRIE PRUNING OPTIMIZATION:
 * After finding a word, set node->word = "" to:
 * 1. Avoid duplicate results
 * 2. Optionally: remove entire branch if no more words below
 *    (advanced optimization not shown here)
 *
 * ==============================================================================
 * ALGORITHM WALKTHROUGH
 * ==============================================================================
 *
 * 1. BUILD TRIE from all target words - O(sum of word lengths)
 *
 *    Words: ["oath", "eat"]
 *    Trie:    (root)
 *            /     \
 *          'o'     'e'
 *           |       |
 *          'a'     'a'
 *           |       |
 *          't'     't'
 *           |       |
 *          'h'*    '*'    (* = word stored here)
 *
 * 2. FOR EACH CELL in board:
 *    - If Trie has child for this character, start DFS
 *    - Otherwise skip (no word can start here)
 *
 * 3. DFS with Trie guidance:
 *    - Move in 4 directions
 *    - For each move, check if Trie has corresponding child
 *    - If yes: continue DFS with that Trie node
 *    - If no: prune (backtrack immediately)
 *    - If node has word: found it! Add to result
 *
 * 4. BACKTRACKING:
 *    - Mark cell as visited (set to '#')
 *    - Explore all 4 directions
 *    - Restore cell to original character
 *
 * ==============================================================================
 * WHY O(m) FOR TRIE OPERATIONS MATTERS HERE
 * ==============================================================================
 *
 * At each DFS step, we make O(1) decision:
 * - Check if children[char] exists
 * - This is array index lookup, not string comparison
 *
 * Without Trie (naive approach):
 * - At each DFS step, compare current path against ALL words
 * - O(number_of_words * word_length) per step
 *
 * With Trie:
 * - O(1) per step regardless of word count
 * - Total: O(board_cells * 4^max_word_length) with aggressive pruning
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Let:
 *   M = board rows
 *   N = board columns
 *   W = number of words
 *   L = maximum word length
 *
 * Time:
 *   - Build Trie: O(W * L)
 *   - DFS: O(M * N * 4^L) worst case, but Trie prunes aggressively
 *   - Effective: Much better due to pruning when path not in Trie
 *
 * Space:
 *   - Trie: O(W * L) for all words
 *   - DFS recursion: O(L) stack depth
 *   - Total: O(W * L)
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. Trie + DFS for word puzzles (Boggle, Word Search)
 * 2. Backtracking with external pruning structure (Trie)
 * 3. In-place visited marking (# character trick)
 * 4. Multiple target search optimization (all words at once)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class TrieNode {
public:
    // Fixed array for 26 lowercase letters
    // children[i] corresponds to character ('a' + i)
    TrieNode* children[26];

    // Store complete word at end node instead of just bool isEnd
    // Advantage: when found during DFS, word is immediately available
    // Empty string means this node is not end of any word
    std::string word;

    TrieNode() : word("") {
        for (int i = 0; i < 26; ++i) children[i] = nullptr;
    }
};

class Solution {
public:
    std::vector<std::string> result;

    // Build Trie from all target words - O(sum of word lengths)
    TrieNode* buildTrie(std::vector<std::string>& words) {
        TrieNode* root = new TrieNode();

        for (const std::string& word : words) {
            TrieNode* node = root;

            // Insert each character
            for (char c : word) {
                int idx = c - 'a';
                if (!node->children[idx]) {
                    node->children[idx] = new TrieNode();
                }
                node = node->children[idx];
            }

            // Store complete word at end node
            // This avoids reconstructing word from DFS path
            node->word = word;
        }

        return root;
    }

    // DFS guided by Trie - prune paths not in Trie
    void dfs(std::vector<std::vector<char>>& board, int r, int c,
             TrieNode* node, int depth = 0) {

        int m = board.size(), n = board[0].size();

        // Bounds check - out of board
        if (r < 0 || r >= m || c < 0 || c >= n) return;

        char ch = board[r][c];

        // Already visited (marked '#') OR no Trie path for this character
        // This is where Trie provides O(1) pruning
        if (ch == '#' || !node->children[ch - 'a']) return;

        // Move to corresponding Trie node
        node = node->children[ch - 'a'];

        std::string indent(depth * 2, ' ');
        std::cout << indent << "Visit (" << r << "," << c << ") '" << ch << "'\n";

        // Found a word! (non-empty string stored at this node)
        if (!node->word.empty()) {
            std::cout << indent << "  FOUND WORD: \"" << node->word << "\"\n";
            result.push_back(node->word);

            // Clear word to avoid duplicates
            // If we find "oath" twice via different paths, only record once
            node->word = "";
        }

        // Mark cell as visited using '#' sentinel
        // This avoids separate visited[][] array
        // O(1) space optimization
        board[r][c] = '#';

        // Explore 4 directions - Trie will prune invalid paths
        dfs(board, r - 1, c, node, depth + 1);  // up
        dfs(board, r + 1, c, node, depth + 1);  // down
        dfs(board, r, c - 1, node, depth + 1);  // left
        dfs(board, r, c + 1, node, depth + 1);  // right

        // Backtrack: restore original character
        // Essential for exploring other paths through this cell
        board[r][c] = ch;
    }

    std::vector<std::string> findWords(std::vector<std::vector<char>>& board,
                                        std::vector<std::string>& words) {
        std::cout << "\n=== BUILD TRIE FROM WORDS ===\n";
        TrieNode* root = buildTrie(words);
        std::cout << "Trie built with " << words.size() << " words\n";

        int m = board.size(), n = board[0].size();

        std::cout << "\n=== DFS FROM EACH CELL ===\n";

        // Try starting DFS from each cell
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                // Optimization: only start if Trie has path for this character
                // This prunes cells that can't start any target word
                if (root->children[board[r][c] - 'a']) {
                    std::cout << "\nStarting DFS from (" << r << "," << c << ") '" << board[r][c] << "':\n";
                    dfs(board, r, c, root);
                }
            }
        }

        return result;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    std::vector<std::vector<char>> board(m, std::vector<char>(n));
    for (int i = 0; i < m; ++i) {
        std::string row;
        fin >> row;
        for (int j = 0; j < n; ++j) {
            board[i][j] = row[j];
        }
    }

    int k;
    fin >> k;
    std::vector<std::string> words(k);
    for (int i = 0; i < k; ++i) fin >> words[i];

    std::cout << "=== WORD SEARCH II ===\n";
    std::cout << "Board:\n";
    for (int i = 0; i < m; ++i) {
        std::cout << "  ";
        for (int j = 0; j < n; ++j) {
            std::cout << board[i][j] << " ";
        }
        std::cout << "\n";
    }

    std::cout << "\nWords to find: [";
    for (int i = 0; i < k; ++i) std::cout << (i > 0 ? ", " : "") << "\"" << words[i] << "\"";
    std::cout << "]\n";

    Solution sol;
    auto result = sol.findWords(board, words);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Found words: [";
    for (size_t i = 0; i < result.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << result[i] << "\"";
    }
    std::cout << "]\n";

    return 0;
}
