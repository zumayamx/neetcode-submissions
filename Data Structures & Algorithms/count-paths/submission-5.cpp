class Solution {
   public:
    int dfs(int& ROWS, int& COLS, int r, int c, vector<vector<int>>& memo) {
        if (r == ROWS || c == COLS) return 0;
        if (memo[r][c] > 0) return memo[r][c];
        if (r == ROWS - 1 && c == COLS - 1) return 1;
        memo[r][c] = dfs(ROWS, COLS, r + 1, c, memo) + dfs(ROWS, COLS, r, c + 1, memo);
        return memo[r][c];
    }
    int uniquePaths(int m, int n) {
        vector<vector<int>> memo(m, vector<int>(n));
        return dfs(m, n, 0, 0, memo);
    }
};
