// O (K * c(n, k)) APPROACH
class Solution {
   public:
    void helper(int i, vector<vector<int>>& combinations, vector<int>& curr, int n, int k) {
        if ((int)curr.size() == k) {
            combinations.push_back(curr);
            return;
        }

        if (i > n) return;

        for (int j = i; j <= n; j++) {
            curr.push_back(j);
            helper(j + 1, combinations, curr, n, k);
            curr.pop_back();
        }
    }
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> combinations;
        vector<int> curr;

        helper(1, combinations, curr, n, k);

        return combinations;
    }
};