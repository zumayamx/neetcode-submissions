// MEMO APPROACH

class Solution {
   public:
    int dfs(string& text1, string& text2, int p1, int p2, vector<vector<int>>& memo) {
        if (p1 >= (int)text1.size() || p2 >= (int)text2.size()) return 0;
        if (memo[p1][p2] != -1) return memo[p1][p2];

        if (text1[p1] == text2[p2]) {
            memo[p1][p2] = 1 + dfs(text1, text2, p1 + 1, p2 + 1, memo);
        } else {
            memo[p1][p2] =
                max(dfs(text1, text2, p1, p2 + 1, memo), dfs(text1, text2, p1 + 1, p2, memo));
        }
        return memo[p1][p2];
    }
    int longestCommonSubsequence(string text1, string text2) {
        vector<vector<int>> memo(text1.size(), vector<int>(text2.size(), -1));
        return dfs(text1, text2, 0, 0, memo);
    }
};
