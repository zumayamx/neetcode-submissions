class Solution {
   public:
    int longestPalindromeSubseq(string s) {
        int ROWS = (int)s.size(), COLS = (int)s.size();

        vector<vector<int>> dp(ROWS, vector<int>(COLS));
        int row = 0;
        int col = 0;
        while (row < ROWS && col < COLS) {
            dp[row][col] = 1;
            row++;
            col++;
        }

        row = ROWS - 2;
        while (row >= 0) {
            int col = row + 1;
            while (col < COLS) {
                if (s[row] == s[col]) {
                    dp[row][col] = 2 + dp[row + 1][col - 1];
                } else {
                    dp[row][col] = max(dp[row + 1][col], dp[row][col - 1]);
                }
                col++;
            }
            row--;
        }

        return dp[0][COLS - 1];
    }
};