// DP BOTTOM UP APPROACH

class Solution {
   public:
    int longestCommonSubsequence(string text1, string text2) {
        int ROWS = (int)text1.size(), COLS = (int)text2.size();
        vector<vector<int>> dp(ROWS + 1, vector<int>(COLS + 1));

        for (int row = ROWS - 1; row >= 0; row--) {
            for (int col = COLS - 1; col >= 0; col--) {
                if (text1[row] == text2[col]) {
                    dp[row][col] = 1 + dp[row + 1][col + 1];
                } else {
                    dp[row][col] = max(dp[row + 1][col], dp[row][col + 1]);
                }
            }
        }

        return dp[0][0];
    }
};
