/*
[0, 4], [0, 5]
[3, 0], [3, 1]

[0, 0], [0, 1] same
[0, 0], [0, 1] same

*/

class Solution {
   public:
    pair<int, int> normalizeCoord(pair<int, int> origin, pair<int, int> coord) {
        return make_pair(coord.first - origin.first, coord.second - origin.second);
    }

    void dfs(vector<vector<int>>& grid, int& ROWS, int& COLS, vector<pair<int, int>>& dirs,
             set<pair<int, int>>& visited, vector<pair<int, int>>& currIsland,
             pair<int, int>& origin_coord, pair<int, int> curr_coord) {
        if (visited.contains(curr_coord)) return;
        visited.insert(curr_coord);

        pair<int, int> nc = normalizeCoord(origin_coord, curr_coord);
        currIsland.push_back(nc);

        for (auto [dr, dc] : dirs) {
            int nr = curr_coord.first + dr, nc = curr_coord.second + dc;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && grid[nr][nc]) {
                dfs(grid, ROWS, COLS, dirs, visited, currIsland, origin_coord, {nr, nc});
            }
        }
    }
    int numDistinctIslands(vector<vector<int>>& grid) {
        int ROWS = (int)grid.size(), COLS = (int)grid[0].size();

        set<pair<int, int>> visited;
        set<vector<pair<int, int>>> uniqueIslands;
        vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (grid[row][col] && !visited.contains({row, col})) {
                    vector<pair<int, int>> currIsland;
                    pair<int, int> origin = {row, col};
                    dfs(grid, ROWS, COLS, dirs, visited, currIsland, origin, {row, col});
                    if (!uniqueIslands.contains(currIsland)) {
                        uniqueIslands.insert(currIsland);
                    }
                }
            }
        }

        return (int)uniqueIslands.size();
    }
};
