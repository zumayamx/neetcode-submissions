// MEMO APPROACH

class Solution {
   public:
    int dfs(vector<string>& strs, int& m, int& n, int zeroes, int ones, int i,
            unordered_map<string, int>& memo) {
        if (i >= (int)strs.size()) return 0;
        string key = to_string(zeroes) + "_" + to_string(ones) + "_" + to_string(i);
        if (memo.contains(key)) return memo[key];

        int cZeroes = 0;
        int cOnes = 0;
        for (char& c : strs[i]) {
            if (c == '0')
                cZeroes++;
            else
                cOnes++;
        }

        int exclude = dfs(strs, m, n, zeroes, ones, i + 1, memo);

        int include = 0;
        if (zeroes + cZeroes <= m && ones + cOnes <= n) {
            include = 1 + dfs(strs, m, n, zeroes + cZeroes, ones + cOnes, i + 1, memo);
        }

        memo[key] = max(exclude, include);

        return memo[key];
    }
    int findMaxForm(vector<string>& strs, int m, int n) {
        unordered_map<string, int> memo;
        return dfs(strs, m, n, 0, 0, 0, memo);
    }
};