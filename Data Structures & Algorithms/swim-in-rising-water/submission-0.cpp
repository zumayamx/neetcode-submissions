
struct ByFirstMin {
    bool operator()(const vector<int>& a, const vector<int>& b) const { return a[0] > b[0]; }
};

class Solution {
   public:
    int swimInWater(vector<vector<int>>& grid) {
        int ROWS = (int)grid.size();
        int COLS = grid[0].size();

        // The min heap saves {time (cost), row dest, col dest} of a given cell
        priority_queue<vector<int>, vector<vector<int>>, ByFirstMin> minHeap;
        minHeap.push({grid[0][0], 0, 0});

        vector<vector<bool>> visited(ROWS, vector<bool>(COLS));
        vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        int minTime = 0;
        while (!minHeap.empty()) {
            auto cur = minHeap.top();
            int time = cur[0];
            int row = cur[1];
            int col = cur[2];
            minHeap.pop();

            if (visited[row][col]) continue;
            visited[row][col] = true;

            minTime = max(minTime, time);

            if (row == ROWS - 1 && col == COLS - 1) break;

            for (auto& [dr, dc] : dirs) {
                int nr = row + dr, nc = col + dc;
                if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !visited[nr][nc]) {
                    minHeap.push({grid[nr][nc], nr, nc});
                }
            }
        }

        return minTime;
    }
};
