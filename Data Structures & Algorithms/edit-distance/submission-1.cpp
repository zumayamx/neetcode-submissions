class Solution {
   public:
    int dfs(string w1, string w2, int i, int j, vector<vector<int>>& memo) {
        if (i >= w1.size() && j < w2.size()) return w2.size() - j;
        if (j >= w2.size() && i < w1.size()) return w1.size() - i;
        if (i >= w1.size() && j >= w2.size()) return 0;
        if (memo[i][j] != -1) return memo[i][j];

        if (w1[i] == w2[j]) {
            memo[i][j] = dfs(w1, w2, i + 1, j + 1, memo);
        } else {
            int insert = 1 + dfs(w1, w2, i, j + 1, memo);
            int del = 1 + dfs(w1, w2, i + 1, j, memo);
            int replace = 1 + dfs(w1, w2, i + 1, j + 1, memo);
            memo[i][j] = min({insert, del, replace});
        }
        return memo[i][j];
    }
    int minDistance(string word1, string word2) {
        vector<vector<int>> memo(word1.size(), vector<int>(word2.size(), -1));
        return dfs(word1, word2, 0, 0, memo);
    }
};
