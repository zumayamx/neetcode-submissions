// BRUTE FORCE APPROACH
class Solution {
   public:
    pair<int, int> normalizeCoordinate(int ori_x, int ori_y, int x, int y) {
        int nx = x - ori_x;
        int ny = y - ori_y;
        return {nx, ny};
    }

    void dfs(int& ROWS, int& COLS, vector<vector<int>>& grid, vector<vector<bool>>& visited,
             int& ori_x, int& ori_y, int x, int y, vector<pair<int, int>>& currIsland) {
        if (grid[x][y] == 0) return;
        visited[x][y] = true;
        pair<int, int> normalizedCoords = normalizeCoordinate(ori_x, ori_y, x, y);
        currIsland.push_back(normalizedCoords);

        vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (auto& [dx, dy] : dirs) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && !visited[nx][ny]) {
                dfs(ROWS, COLS, grid, visited, ori_x, ori_y, nx, ny, currIsland);
            }
        }
    }

    int numDistinctIslands(vector<vector<int>>& grid) {
        int ROWS = (int)grid.size();
        int COLS = (int)grid[0].size();

        vector<vector<bool>> visited(ROWS, vector<bool>(COLS));
        set<vector<pair<int, int>>> uniqueIslands;

        for (int x = 0; x < ROWS; x++) {
            for (int y = 0; y < COLS; y++) {
                if (grid[x][y] == 1 && !visited[x][y]) {
                    int ori_x = x, ori_y = y;
                    vector<pair<int, int>> currIsland;
                    dfs(ROWS, COLS, grid, visited, ori_x, ori_y, x, y, currIsland);

                    if (!uniqueIslands.contains(currIsland)) {
                        uniqueIslands.insert(currIsland);
                    }
                }
            }
        }

        return (int)uniqueIslands.size();
    }
};
