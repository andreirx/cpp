/*******************************************************************************
 * Minimum Jump Game (Jump Game II)
 * 
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * This problem CAN be solved with DP O(n^2), but the optimal solution is
 * GREEDY with BFS-like thinking: O(n) time.
 *
 * BFS INTERPRETATION:
 *   - Level 0: positions reachable in 0 jumps (just index 0)
 *   - Level 1: positions reachable in 1 jump (indices 1 to nums[0])
 *   - Level k: positions reachable in k jumps
 *
 * We track the "farthest" position reachable at each level. When we exhaust
 * the current level (reach currentEnd), we increment jumps and update
 * currentEnd to farthest.
 *
 * STATE (implicit):
 *   - currentEnd: rightmost index of current BFS level
 *   - farthest: rightmost index reachable from current level
 *   - jumps: current BFS level (number of jumps made)
 *
 * =============================================================================
 * WHY GREEDY WORKS
 * =============================================================================
 * GREEDY CHOICE PROPERTY:
 *   Within a jump level, it doesn't matter WHICH position you're at - only
 *   the farthest you can reach matters for the next level.
 *
 *   Proof: If position A reaches farther than B in the same level, choosing
 *   A never hurts. All positions in the current level cost the same (1 more
 *   jump). So we only care about maximizing reach.
 *
 * OPTIMAL SUBSTRUCTURE:
 *   Minimum jumps to reach end = minimum jumps to reach some position in
 *   level k that can reach end in one more jump.
 *
 * =============================================================================
 * DP FORMULATION (for reference, not used here)
 * =============================================================================
 *   dp[i] = minimum jumps to reach index i
 *   dp[i] = min(dp[j] + 1) for all j where j < i and j + nums[j] >= i
 *
 * This is O(n^2). Greedy reduces to O(n) by observing we don't need to track
 * exact positions - just the level boundaries.
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - single pass through array
 * Space: O(1) - only three variables
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * No DP table. Three integer variables:
 *   - jumps (4 bytes)
 *   - currentEnd (4 bytes)
 *   - farthest (4 bytes)
 *
 * Total: 12 bytes regardless of input size.
 *
 * =============================================================================
 * ITERATION ORDER
 * =============================================================================
 * Left to right, from index 0 to n-2 (not n-1, since at n-1 we're done).
 *
 * Key invariants at index i:
 *   - farthest = max reach from indices 0..i
 *   - currentEnd = right boundary of current BFS level
 *   - When i reaches currentEnd, we've exhausted current level -> jump
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

int minJumps(std::vector<int>& nums) {
    int n = nums.size();

    // Edge case: already at the end
    if (n <= 1) return 0;

    int jumps = 0;       // Current BFS level (number of jumps made)
    int currentEnd = 0;  // Right boundary of current BFS level
    int farthest = 0;    // Maximum index reachable from current level

    std::cout << "\n=== GREEDY BFS ALGORITHM ===\n";
    std::cout << "Track: currentEnd (range boundary), farthest (max reach)\n\n";

    // Iterate through positions 0 to n-2
    // Why n-2? At n-1 we're done; no jump needed FROM the last position
    for (int i = 0; i < n - 1; ++i) {
        // Update farthest reachable position from any index in current level
        // i + nums[i] = farthest index reachable by jumping from i
        farthest = std::max(farthest, i + nums[i]);

        std::cout << "Index " << i << ": value=" << nums[i] << ", can reach " << i + nums[i] << "\n";
        std::cout << "  farthest = max(farthest, " << i << "+" << nums[i] << ") = " << farthest << "\n";

        // Visualize: show array with current position and level boundary
        std::cout << "  [";
        for (int j = 0; j < n; ++j) {
            if (j == i) std::cout << "*";
            std::cout << nums[j];
            if (j == currentEnd) std::cout << "|";
            if (j < n - 1) std::cout << " ";
        }
        std::cout << "]  (* = current, | = jump boundary)\n";

        // Reached end of current BFS level?
        if (i == currentEnd) {
            // Must make a jump to continue
            jumps++;
            // New level extends to farthest reachable position
            currentEnd = farthest;
            std::cout << "  * Reached boundary! Jump #" << jumps << ", new boundary = " << currentEnd << "\n";

            // Can we reach the end from this level?
            if (currentEnd >= n - 1) {
                std::cout << "  * Can reach end!\n";
                break;
            }
        }
        std::cout << "\n";
    }

    return jumps;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== MINIMUM JUMP GAME ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Goal: Minimum jumps to reach last index\n";

    int result = minJumps(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Minimum jumps needed: " << result << "\n";

    return 0;
}
