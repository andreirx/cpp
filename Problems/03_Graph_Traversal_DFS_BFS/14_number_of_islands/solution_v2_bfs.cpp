/**
 * Number of Islands - BFS
 *
 * Approach: BFS from each unvisited land cell
 * Time Complexity: O(m * n)
 * Space Complexity: O(min(m, n)) for the queue
 */

#include <vector>
#include <queue>

class Solution {
public:
    int numIslands(std::vector<std::vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int m = grid.size();
        int n = grid[0].size();
        int count = 0;

        const int dx[] = {-1, 1, 0, 0};
        const int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '1') {
                    count++;
                    bfs(grid, i, j, dx, dy);
                }
            }
        }

        return count;
    }

private:
    void bfs(std::vector<std::vector<char>>& grid, int startX, int startY,
             const int dx[], const int dy[]) {
        int m = grid.size();
        int n = grid[0].size();

        std::queue<std::pair<int, int>> q;
        q.push({startX, startY});
        grid[startX][startY] = '0';  // Mark visited immediately!

        while (!q.empty()) {
            auto [x, y] = q.front();  // C++17, use .first/.second for C++11
            q.pop();

            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d];
                int ny = y + dy[d];

                if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                    grid[nx][ny] == '1') {
                    grid[nx][ny] = '0';  // Mark BEFORE pushing
                    q.push({nx, ny});
                }
            }
        }
    }
};

/*
 * Why mark before pushing (not after popping)?
 *
 * If we mark after popping:
 * - Same cell can be added multiple times from different neighbors
 * - Queue grows larger than necessary
 * - Duplicate processing
 *
 * Mark before push ensures each cell enters queue at most once.
 */

// C++11 compatible version
class SolutionCpp11 {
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
                    bfs(grid, i, j, m, n);
                }
            }
        }

        return count;
    }

private:
    void bfs(std::vector<std::vector<char>>& grid, int si, int sj, int m, int n) {
        std::queue<std::pair<int, int>> q;
        q.push(std::make_pair(si, sj));
        grid[si][sj] = '0';

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        while (!q.empty()) {
            std::pair<int, int> curr = q.front();
            q.pop();
            int x = curr.first;
            int y = curr.second;

            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d];
                int ny = y + dy[d];

                if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                    grid[nx][ny] == '1') {
                    grid[nx][ny] = '0';
                    q.push(std::make_pair(nx, ny));
                }
            }
        }
    }
};
