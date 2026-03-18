/**
 * Letter Combinations of a Phone Number - Cartesian Product Backtracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Each digit maps to a set of letters. We need all combinations where we pick
 * one letter from each digit's set. This is a Cartesian product:
 *
 *   digits = "23"
 *   2 -> {a, b, c}
 *   3 -> {d, e, f}
 *   result = {a,b,c} x {d,e,f} = {ad, ae, af, bd, be, bf, cd, ce, cf}
 *
 * The backtracking tree has:
 *   - Depth = number of digits
 *   - Branching factor = letters per digit (3 or 4)
 *   - Every leaf is a valid result (no pruning needed)
 *
 * ============================================================================
 * UNDER THE HOOD: Why Backtracking Over Nested Loops?
 * ============================================================================
 * For fixed depth, nested loops work:
 *   for (c1 : map['2'])
 *     for (c2 : map['3'])
 *       result.push({c1, c2});
 *
 * But depth is runtime-dependent. Backtracking handles variable depth
 * naturally - the recursion depth equals the number of digits.
 *
 * Alternative: Iterative BFS-style expansion
 *   result = {""}
 *   for each digit:
 *     expand each string in result with all letters for that digit
 *
 * Both approaches have same time complexity. Recursive is cleaner for
 * problems that need pruning; iterative avoids stack overhead.
 *
 * ============================================================================
 * UNDER THE HOOD: String Operations
 * ============================================================================
 * We use push_back/pop_back for O(1) amortized operations:
 *   - push_back(char): Append char, may reallocate if capacity exceeded
 *   - pop_back(): Decrement size, no deallocation
 *
 * Passing string by reference (&current) is critical:
 *   - By value: O(n) copy per recursive call
 *   - By reference: O(1), all frames share same string
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(4^n * n)
 *   - 4^n combinations (7 and 9 have 4 letters)
 *   - n to copy each combination to result
 *
 * Space: O(n) for recursion stack (result storage is unavoidable)
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Phone keypad mapping: digit -> letters
// Index 0,1 are empty (no letters for those digits)
// Using array for O(1) lookup vs hash map's O(1) amortized
const std::string MAPPING[] = {
    "",     // 0
    "",     // 1
    "abc",  // 2
    "def",  // 3
    "ghi",  // 4
    "jkl",  // 5
    "mno",  // 6
    "pqrs", // 7 (4 letters!)
    "tuv",  // 8
    "wxyz"  // 9 (4 letters!)
};

// Global for visualization
int recursionDepth = 0;

/**
 * backtrack - Generate all letter combinations recursively
 *
 * @param digits  Input digit string
 * @param index   Current position in digits (0 to digits.length())
 * @param current Current letter combination being built
 * @param result  Accumulator for all valid combinations
 *
 * HOW IT WORKS:
 * 1. Base case: processed all digits -> save current combination
 * 2. Get letters for current digit
 * 3. Try each letter: append, recurse, remove (backtrack)
 */
void backtrack(const std::string& digits, int index, std::string& current,
               std::vector<std::string>& result) {

    std::string indent(recursionDepth * 2, ' ');

    // BASE CASE: All digits processed, save this combination
    if (index == static_cast<int>(digits.length())) {
        std::cout << indent << "COMPLETE: \"" << current << "\"\n";
        result.push_back(current);
        return;
    }

    // Get letters for current digit
    // digits[index] is a char like '2', subtract '0' to get int 2
    int digit = digits[index] - '0';
    const std::string& letters = MAPPING[digit];

    std::cout << indent << "Processing digit '" << digits[index]
              << "' -> \"" << letters << "\" (index " << index << ")\n";

    // Try each letter for this digit
    for (char letter : letters) {
        std::cout << indent << "  Choose '" << letter << "'\n";

        // CHOOSE: Append this letter to current combination
        current.push_back(letter);

        recursionDepth++;

        // EXPLORE: Move to next digit
        backtrack(digits, index + 1, current, result);

        recursionDepth--;

        // UNCHOOSE: Remove the letter (backtrack)
        current.pop_back();

        std::cout << indent << "  Backtrack from '" << letter << "'\n";
    }
}

/**
 * letterCombinations - Main algorithm entry point
 *
 * @param digits String of digits '2'-'9'
 * @return All possible letter combinations
 */
std::vector<std::string> letterCombinations(const std::string& digits) {
    std::vector<std::string> result;

    // Edge case: empty input -> empty output (not [""])
    if (digits.empty()) {
        std::cout << "Empty input, returning empty result\n";
        return result;
    }

    std::string current;  // Will be built up during backtracking

    std::cout << "Starting backtracking for digits \"" << digits << "\"\n\n";

    backtrack(digits, 0, current, result);

    return result;
}

/**
 * Alternative: Iterative BFS-style approach
 *
 * Included for comparison. Same complexity, different style.
 */
std::vector<std::string> letterCombinationsIterative(const std::string& digits) {
    if (digits.empty()) return {};

    std::vector<std::string> result = {""};  // Start with empty string

    std::cout << "=== ITERATIVE APPROACH ===\n";

    for (char digit : digits) {
        int d = digit - '0';
        const std::string& letters = MAPPING[d];

        std::cout << "Processing digit '" << digit << "' -> \"" << letters << "\"\n";
        std::cout << "Current result size: " << result.size() << "\n";

        std::vector<std::string> newResult;

        // Expand each existing combination with each letter
        for (const std::string& existing : result) {
            for (char letter : letters) {
                newResult.push_back(existing + letter);
            }
        }

        result = std::move(newResult);  // Move, don't copy
        std::cout << "New result size: " << result.size() << "\n\n";
    }

    return result;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: digit string (e.g., "23")
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: digits (string of 2-9)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string digits;
    fin >> digits;

    std::cout << "=== LETTER COMBINATIONS OF PHONE NUMBER ===\n";
    std::cout << "Input digits: \"" << digits << "\"\n";
    std::cout << "Mapping:\n";
    for (int i = 2; i <= 9; ++i) {
        std::cout << "  " << i << " -> \"" << MAPPING[i] << "\"\n";
    }
    std::cout << "\n";

    // Use recursive approach
    std::cout << "=== RECURSIVE BACKTRACKING ===\n\n";
    auto result = letterCombinations(digits);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Found " << result.size() << " combination(s):\n";
    for (const auto& combo : result) {
        std::cout << "\"" << combo << "\"\n";
    }

    // Also demonstrate iterative approach
    std::cout << "\n";
    auto iterResult = letterCombinationsIterative(digits);
    std::cout << "Iterative result matches: "
              << (result == iterResult ? "YES" : "NO") << "\n";

    return 0;
}
