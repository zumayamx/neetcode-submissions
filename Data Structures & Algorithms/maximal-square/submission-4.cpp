/*
[1, 0]
[1, 1]

maxSide

[1, 1, 0]
[1, 1, 1]
[1, 1, 1]

[2, 1, 0]
[2, 2, 1]
[1, 1, 1]

*/

class Solution {
   public:
    int expand(int& ROWS, int& COLS, vector<vector<char>>& matrix, int row, int col,
               vector<vector<int>>& memo) {
        if (row >= ROWS || col >= COLS || matrix[row][col] == '0') return 0;
        if (memo[row][col] > 0) return memo[row][col];

        memo[row][col] = 1 + min({expand(ROWS, COLS, matrix, row + 1, col, memo),
                                  expand(ROWS, COLS, matrix, row, col + 1, memo),
                                  expand(ROWS, COLS, matrix, row + 1, col + 1, memo)});

        return memo[row][col];
    }
    int maximalSquare(vector<vector<char>>& matrix) {
        int ROWS = (int)matrix.size(), COLS = (int)matrix[0].size();

        vector<vector<int>> memo(ROWS, vector<int>(COLS));

        int maxArea = 0;
        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (matrix[row][col] == '1') {
                    maxArea = max(maxArea, expand(ROWS, COLS, matrix, row, col, memo));
                }
            }
        }

        return maxArea * maxArea;
    }
};