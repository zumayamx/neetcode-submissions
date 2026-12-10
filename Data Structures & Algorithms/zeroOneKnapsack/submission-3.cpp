// MEMOIZATION APPROACH, TIME LIMIT

class Solution {
   public:
    int dfs(int& n, int& CAP, vector<int>& profit, vector<int>& weight, int currWeight,
            int currItem, vector<vector<int>>& memo) {
        if (currItem >= n) return 0;
        if (memo[currWeight][currItem] > -1) return memo[currWeight][currItem];
        if (currWeight + weight[currItem] > CAP) {
            memo[currWeight][currItem] =
                dfs(n, CAP, profit, weight, currWeight, currItem + 1, memo);
            return memo[currWeight][currItem];
        };

        memo[currWeight][currItem] =
            max(profit[currItem] +
                    dfs(n, CAP, profit, weight, currWeight + weight[currItem], currItem + 1, memo),
                dfs(n, CAP, profit, weight, currWeight, currItem + 1, memo));

        return memo[currWeight][currItem];
    }
    int maximumProfit(vector<int>& profit, vector<int>& weight, int capacity) {
        int n = (int)weight.size();
        vector<vector<int>> memo(capacity + 1, vector<int>(n + 1, -1));
        return dfs(n, capacity, profit, weight, 0, 0, memo);
    }
};
