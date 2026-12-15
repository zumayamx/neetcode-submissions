class Solution {
   public:
    string shortestCommonSupersequence(string str1, string str2) {
        int ROWS = (int)str1.size(), COLS = (int)str2.size();
        vector<vector<int>> dp(ROWS + 1, vector<int>(COLS + 1));

        for (int r = ROWS - 1; r >= 0; r--) {
            dp[r][COLS] = (int)str1.size() - r;
        }

        for (int c = COLS - 1; c >= 0; c--) {
            dp[ROWS][c] = (int)str2.size() - c;
        }

        for (int row = ROWS - 1; row >= 0; row--) {
            for (int col = COLS - 1; col >= 0; col--) {
                if (str1[row] == str2[col]) {
                    dp[row][col] = 1 + dp[row + 1][col + 1];
                } else {
                    dp[row][col] = min(1 + dp[row + 1][col], 1 + dp[row][col + 1]);
                }
            }
        }

        string ans;
        int row = 0;
        int col = 0;
        while (row < ROWS || col < COLS) {
            if (row == ROWS && col < COLS) {
                ans += str2[col];
                col++;
            } else if (col == COLS && row < ROWS) {
                ans += str1[row];
                row++;
            } else {
                if (str1[row] == str2[col]) {
                    ans += str1[row];
                    row++;
                    col++;
                } else {
                    if (dp[row + 1][col] < dp[row][col + 1]) {
                        ans += str1[row];
                        row++;
                    } else {
                        ans += str2[col];
                        col++;
                    }
                }
            }
        }

        return ans;
    }
};