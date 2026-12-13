class Solution {
   public:
    int minDistance(string word1, string word2) {
        int ROWS = (int)word2.size(), COLS = (int)word1.size();

        vector<vector<int>> dp(ROWS + 1, vector<int>(COLS + 1, 0));

        for (int c = 0; c < COLS; c++) {
            dp[ROWS][c] = (int)word1.size() - c;
        }

        for (int r = 0; r < ROWS; r++) {
            dp[r][COLS] = (int)word2.size() - r;
        }

        for (int row = ROWS - 1; row >= 0; row--) {
            for (int col = COLS - 1; col >= 0; col--) {
                if (word2[row] == word1[col]) {
                    dp[row][col] = dp[row + 1][col + 1];
                } else {
                    int insert = 1 + dp[row + 1][col];
                    int del = 1 + dp[row][col + 1];
                    int replace = 1 + dp[row + 1][col + 1];
                    dp[row][col] = min({insert, del, replace});
                }
            }
        }

        return dp[0][0];
    }
};
