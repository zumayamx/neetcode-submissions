class Solution {
   public:
    int numDistinct(string s, string t) {
        int ROWS = (int)t.size(), COLS = (int)s.size();

        vector<vector<unsigned long long>> dp(ROWS + 1, vector<unsigned long long>(COLS + 1, 0));
        for (int c = COLS; c >= 0; c--) {
            dp[ROWS][c] = 1;
        }

        for (int row = ROWS - 1; row >= 0; row--) {
            for (int col = COLS - 1; col >= 0; col--) {
                if (t[row] == s[col]) {
                    dp[row][col] = dp[row + 1][col + 1] + dp[row][col + 1];
                } else {
                    dp[row][col] = dp[row][col + 1];
                }
            }
        }

        return dp[0][0];
    }
};
