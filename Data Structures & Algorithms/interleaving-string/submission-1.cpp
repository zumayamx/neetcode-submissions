class Solution {
   public:
    bool dfs(string s1, string s2, string s3, int i, int j, vector<vector<int>>& memo) {
        if (i >= (int)s1.size() && j >= (int)s2.size()) return true;
        if (memo[i][j] != -1) return memo[i][j];

        bool S1 = false, S2 = false;
        if (i < (int)s1.size() && s1[i] == s3[i + j]) {
            S1 = dfs(s1, s2, s3, i + 1, j, memo);
        }
        if (j < (int)s2.size() && s2[j] == s3[i + j]) {
            S2 = dfs(s1, s2, s3, i, j + 1, memo);
        }

        memo[i][j] = S1 || S2 ? 1 : 0;

        return memo[i][j];
    }

    bool isInterleave(string s1, string s2, string s3) {
        if ((int)s1.size() + (int)s2.size() != (int)s3.size()) return false;
        vector<vector<int>> memo(s1.size()+1, vector<int>(s2.size()+1, -1));
        return dfs(s1, s2, s3, 0, 0, memo);
    }
};
