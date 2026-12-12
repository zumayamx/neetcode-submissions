class Solution {
   public:
    int dfs(string& t, string& s, int i, int j, vector<vector<int>>& memo) {
        if (i == (int)t.size()) return 1;
        if (j == (int)s.size()) return 0;
        if (memo[i][j] != -1) return memo[i][j];

        if (t[i] == s[j]) {
            memo[i][j] = dfs(t, s, i + 1, j + 1, memo) + dfs(t, s, i, j + 1, memo);
        } else {
            memo[i][j] = dfs(t, s, i, j + 1, memo);
        }

        return memo[i][j];
    }
    int numDistinct(string s, string t) {
        vector<vector<int>> memo((int)t.size(), vector<int>((int)s.size(), -1));
        return dfs(t, s, 0, 0, memo);
    }
};
