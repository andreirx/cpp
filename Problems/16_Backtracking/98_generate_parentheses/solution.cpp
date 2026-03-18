/**
 * Generate Parentheses - Constrained Backtracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Generate all valid combinations of n pairs of parentheses.
 *
 * The key is enforcing TWO constraints during generation:
 *   1. open <= n:     Cannot use more than n '(' characters
 *   2. close < open:  Cannot have more ')' than '(' at any prefix
 *
 * These constraints guarantee every generated string is valid, so we never
 * build invalid strings and filter them out.
 *
 * Decision at each position:
 *   - Add '(' if open < n (haven't used all open parens)
 *   - Add ')' if close < open (have unclosed parens to close)
 *
 * ============================================================================
 * UNDER THE HOOD: Why close < open (not close <= open)?
 * ============================================================================
 * At any point in a valid prefix:
 *   - Number of '(' must be >= number of ')'
 *   - If we've used 'open' opens and 'close' closes, we can add ')'
 *     only if there's an unmatched '(' (i.e., close < open)
 *
 * Example of invalid state prevented:
 *   "()" has open=1, close=1
 *   If we allowed close <= open, we could add ')' to get "())"
 *   But "()" is NOT invalid; we just can't add more ')' from here
 *
 * The constraint close < open (not <=) is correct.
 *
 * ============================================================================
 * UNDER THE HOOD: Catalan Numbers
 * ============================================================================
 * The number of valid n-parentheses strings is the n-th Catalan number:
 *
 *   C(n) = (2n)! / ((n+1)! * n!)
 *        = C(2n, n) / (n+1)
 *
 *   n=1: 1, n=2: 2, n=3: 5, n=4: 14, n=5: 42, n=6: 132, n=7: 429, n=8: 1430
 *
 * Catalan numbers also count:
 *   - Binary trees with n internal nodes
 *   - Ways to triangulate a convex polygon with n+2 sides
 *   - Paths from (0,0) to (n,n) that don't cross the diagonal
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(4^n / sqrt(n)) - bounded by Catalan number
 *       Each string takes O(n) to build
 *
 * Space: O(n) for recursion stack
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Global for visualization
int recursionDepth = 0;
int validCount = 0;

/**
 * backtrack - Generate valid parentheses strings recursively
 *
 * @param current Current partial string being built
 * @param open    Number of '(' used so far
 * @param close   Number of ')' used so far
 * @param n       Target number of pairs
 * @param result  Accumulator for valid strings
 *
 * HOW IT WORKS:
 * 1. Base case: string complete when length = 2*n
 * 2. Try adding '(' if open < n
 * 3. Try adding ')' if close < open
 * 4. Both branches may be taken (unlike single-choice problems)
 */
void backtrack(std::string& current, int open, int close, int n,
               std::vector<std::string>& result) {

    std::string indent(recursionDepth * 2, ' ');

    // BASE CASE: String complete
    if (static_cast<int>(current.length()) == 2 * n) {
        validCount++;
        std::cout << indent << "COMPLETE #" << validCount << ": \""
                  << current << "\"\n";
        result.push_back(current);
        return;
    }

    std::cout << indent << "At \"" << current << "\" (open=" << open
              << ", close=" << close << ")\n";

    // CHOICE 1: Add '(' if we haven't used all n
    if (open < n) {
        std::cout << indent << "  Adding '(' (open " << open << " < n " << n << ")\n";

        current.push_back('(');
        recursionDepth++;

        backtrack(current, open + 1, close, n, result);

        recursionDepth--;
        current.pop_back();

        std::cout << indent << "  Backtrack from '('\n";
    }

    // CHOICE 2: Add ')' if there are unclosed '('
    if (close < open) {
        std::cout << indent << "  Adding ')' (close " << close << " < open " << open << ")\n";

        current.push_back(')');
        recursionDepth++;

        backtrack(current, open, close + 1, n, result);

        recursionDepth--;
        current.pop_back();

        std::cout << indent << "  Backtrack from ')'\n";
    }

    // Note: If open == n and close == open, no moves possible
    // But this only happens when current.length() == 2*n, which is the base case
}

/**
 * generateParenthesis - Main algorithm entry point
 *
 * @param n Number of parentheses pairs
 * @return All valid combinations of n pairs of parentheses
 */
std::vector<std::string> generateParenthesis(int n) {
    std::vector<std::string> result;

    if (n == 0) {
        return result;  // No pairs means no valid strings
    }

    std::string current;

    std::cout << "Generating all valid combinations of " << n << " pairs...\n\n";

    backtrack(current, 0, 0, n, result);

    return result;
}

/**
 * catalanNumber - Calculate n-th Catalan number
 *
 * Used to verify our result count matches theoretical expectation.
 */
long long catalanNumber(int n) {
    if (n <= 1) return 1;

    // C(n) = C(2n, n) / (n+1)
    // Calculate using multiplicative formula to avoid overflow
    long long result = 1;
    for (int i = 0; i < n; ++i) {
        result = result * (2 * n - i) / (i + 1);
    }
    return result / (n + 1);
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: n (number of pairs)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n (number of parentheses pairs)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== GENERATE PARENTHESES ===\n";
    std::cout << "n = " << n << " pairs\n";
    std::cout << "Expected count (Catalan number): " << catalanNumber(n) << "\n\n";

    auto result = generateParenthesis(n);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Generated " << result.size() << " valid combination(s):\n";

    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  " << (i + 1) << ". \"" << result[i] << "\"\n";
    }

    // Verify count matches Catalan number
    std::cout << "\nVerification: Generated " << result.size()
              << ", Catalan(" << n << ") = " << catalanNumber(n);
    if (static_cast<long long>(result.size()) == catalanNumber(n)) {
        std::cout << " - MATCH!\n";
    } else {
        std::cout << " - MISMATCH!\n";
    }

    return 0;
}
