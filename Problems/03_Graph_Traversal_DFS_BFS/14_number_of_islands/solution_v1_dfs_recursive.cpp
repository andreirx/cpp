/**
 * Number of Islands - DFS Recursive
 *
 * Approach: For each unvisited land, DFS to mark entire island
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n) for recursion stack in worst case
 */

#include <vector>

class Solution {
public:
    int numIslands(std::vector<std::vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int m = grid.size();
        int n = grid[0].size();
        int count = 0;

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '1') {
                    count++;
                    dfs(grid, i, j);
                }
            }
        }

        return count;
    }

private:
    void dfs(std::vector<std::vector<char>>& grid, int i, int j) {
        int m = grid.size();
        int n = grid[0].size();

        // Bounds check and water check
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') {
            return;
        }

        // Mark as visited (sink the island)
        grid[i][j] = '0';

        // Visit all 4 neighbors
        dfs(grid, i - 1, j);  // up
        dfs(grid, i + 1, j);  // down
        dfs(grid, i, j - 1);  // left
        dfs(grid, i, j + 1);  // right
    }
};

/*
 * Walkthrough:
 * grid = [
 *   ["1","1","0"],
 *   ["1","0","0"],
 *   ["0","0","1"]
 * ]
 *
 * (0,0)='1': count=1, dfs marks (0,0),(0,1),(1,0) as '0'
 * (0,1)='0': skip (already visited)
 * (0,2)='0': skip (water)
 * (1,0)='0': skip (already visited)
 * ...
 * (2,2)='1': count=2, dfs marks (2,2) as '0'
 *
 * Return 2
 */

// Alternative: Using direction array
class SolutionDirections {
public:
    int numIslands(std::vector<std::vector<char>>& grid) {
        if (grid.empty()) return 0;

        int count = 0;
        for (int i = 0; i < static_cast<int>(grid.size()); ++i) {
            for (int j = 0; j < static_cast<int>(grid[0].size()); ++j) {
                if (grid[i][j] == '1') {
                    count++;
                    dfs(grid, i, j);
                }
            }
        }
        return count;
    }

private:
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    void dfs(std::vector<std::vector<char>>& grid, int x, int y) {
        grid[x][y] = '0';

        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx >= 0 && nx < static_cast<int>(grid.size()) &&
                ny >= 0 && ny < static_cast<int>(grid[0].size()) &&
                grid[nx][ny] == '1') {
                dfs(grid, nx, ny);
            }
        }
    }
};
