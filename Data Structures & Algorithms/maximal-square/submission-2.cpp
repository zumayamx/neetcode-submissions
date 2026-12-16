class Solution {
   public:
    int expand(vector<vector<char>>& matrix, int row, int col, vector<vector<int>>& memo) {
        if (row >= (int)matrix.size() || col >= (int)matrix[0].size() || matrix[row][col] == '0')
            return 0;

        if (memo[row][col] > 0) return memo[row][col];

        memo[row][col] =
            1 + min({expand(matrix, row + 1, col, memo), expand(matrix, row, col + 1, memo),
                     expand(matrix, row + 1, col + 1, memo)});

        return memo[row][col];
    }
    int maximalSquare(vector<vector<char>>& matrix) {
        int ROWS = (int)matrix.size();
        int COLS = (int)matrix[0].size();

        vector<vector<int>> memo(ROWS, vector<int>(COLS));
        int maxArea = 0;
        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (matrix[row][col] == '1') {
                    maxArea = max(maxArea, expand(matrix, row, col, memo));
                }
            }
        }

        return maxArea * maxArea;
    }
};