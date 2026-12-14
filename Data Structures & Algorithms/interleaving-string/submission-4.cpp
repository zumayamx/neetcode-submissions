class Solution {
   public:
    bool isInterleave(string s1, string s2, string s3) {
        if ((int)s1.size() + (int)s2.size() != (int)s3.size()) return false;
        int ROWS = (int)s1.size(), COLS = (int)s2.size();

        vector<vector<int>> dp(ROWS + 1, vector<int>(COLS + 1, 0));
        dp[ROWS][COLS] = 1;

        for (int c = COLS - 1; c >= 0; c--) {
            if (s2[c] == s3[ROWS + c]) {
                dp[ROWS][c] = dp[ROWS][c + 1];
            }
        }

        for (int r = ROWS - 1; r >= 0; r--) {
            if (s1[r] == s3[COLS + r]) {
                dp[r][COLS] = dp[r + 1][COLS];
            }
        }

        for (int row = ROWS - 1; row >= 0; row--) {
            for (int col = COLS - 1; col >= 0; col--) {
                bool S1 = false, S2 = false;
                if (s1[row] == s3[row + col]) {
                    S1 = dp[row + 1][col];
                }
                if (s2[col] == s3[row + col]) {
                    S2 = dp[row][col + 1];
                }
                dp[row][col] = S1 || S2;
            }
        }

        return dp[0][0];
    }
};
