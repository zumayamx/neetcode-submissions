class Solution {
   public:
    int dfs(string& s, int left, int right, vector<vector<int>>& memo) {
        if (left > right) return 0;
        if (left == right) return 1;
        if (memo[left][right] > 0) return memo[left][right];

        if (s[left] == s[right]) {
            memo[left][right] = 2 + dfs(s, left + 1, right - 1, memo);
            return memo[left][right];
        }

        memo[left][right] = max(dfs(s, left + 1, right, memo), dfs(s, left, right - 1, memo));
        return memo[left][right];
    }
    int longestPalindromeSubseq(string s) {
        int sLen = (int)s.size();
        vector<vector<int>> memo(sLen, vector<int>(sLen));
        return dfs(s, 0, sLen - 1, memo);
    }
};