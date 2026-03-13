/**
 * Number of Islands - Iterative DFS
 *
 * Approach: DFS using explicit stack (no recursion)
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n) for the stack
 *
 * When to use: When recursion depth might exceed stack limit
 */

#include <vector>
#include <stack>

class Solution {
public:
    int numIslands(std::vector<std::vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int m = grid.size();
        int n = grid[0].size();
        int count = 0;

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '1') {
                    count++;

                    // Iterative DFS
                    std::stack<std::pair<int, int>> stk;
                    stk.push({i, j});
                    grid[i][j] = '0';

                    while (!stk.empty()) {
                        auto [x, y] = stk.top();
                        stk.pop();

                        for (int d = 0; d < 4; ++d) {
                            int nx = x + dx[d];
                            int ny = y + dy[d];

                            if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                                grid[nx][ny] == '1') {
                                grid[nx][ny] = '0';  // Mark before push
                                stk.push({nx, ny});
                            }
                        }
                    }
                }
            }
        }

        return count;
    }
};

/*
 * DFS with stack vs recursion:
 *
 * Recursion:
 * - Cleaner code
 * - Limited by call stack size (system dependent)
 * - Can cause stack overflow for very large grids
 *
 * Explicit stack:
 * - More verbose
 * - Limited only by heap memory
 * - Safer for large inputs
 *
 * Interview tip: Know both. Mention trade-offs.
 */

// Both recursive AND iterative implementations shown
// Be ready to convert between them on the spot!
