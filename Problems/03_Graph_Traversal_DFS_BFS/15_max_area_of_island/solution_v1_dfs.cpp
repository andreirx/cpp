/**
 * Max Area of Island - DFS
 * Time: O(m*n), Space: O(m*n) recursion stack
 */
#include <vector>
#include <algorithm>

class Solution {
public:
    int maxAreaOfIsland(std::vector<std::vector<int>>& grid) {
        int maxArea = 0;
        for (int i = 0; i < (int)grid.size(); ++i) {
            for (int j = 0; j < (int)grid[0].size(); ++j) {
                if (grid[i][j] == 1) {
                    maxArea = std::max(maxArea, dfs(grid, i, j));
                }
            }
        }
        return maxArea;
    }

private:
    int dfs(std::vector<std::vector<int>>& grid, int i, int j) {
        if (i < 0 || i >= (int)grid.size() ||
            j < 0 || j >= (int)grid[0].size() ||
            grid[i][j] != 1) {
            return 0;
        }
        grid[i][j] = 0;  // mark visited
        return 1 + dfs(grid, i-1, j) + dfs(grid, i+1, j)
                 + dfs(grid, i, j-1) + dfs(grid, i, j+1);
    }
};
