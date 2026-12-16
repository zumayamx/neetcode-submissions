class Solution {
   public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int ROWS = (int)board.size();
        int COLS = (int)board[0].size();

        vector<unordered_set<char>> rowDigits(ROWS);
        vector<unordered_set<char>> colDigits(COLS);
        vector<vector<unordered_set<char>>> boxDigits(3, vector<unordered_set<char>>(3));

        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (board[row][col] != '.') {
                    if (rowDigits[row].contains(board[row][col]) ||
                        colDigits[col].contains(board[row][col]) ||
                        boxDigits[row / 3][col / 3].contains(board[row][col])) {
                        return false;
                    }
                    rowDigits[row].insert(board[row][col]);
                    colDigits[col].insert(board[row][col]);
                    boxDigits[row / 3][col / 3].insert(board[row][col]);
                }
            }
        }

        return true;
    }
};
