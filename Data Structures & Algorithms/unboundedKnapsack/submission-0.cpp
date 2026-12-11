class Solution {
   public:
    int dfs(vector<int>& profit, vector<int>& weight, int& capacity, int item, int curr_weight,
            vector<vector<int>>& memo) {
        if (item >= (int)profit.size()) return 0;
        if (memo[item][curr_weight] > -1) return memo[item][curr_weight];

        int skip = dfs(profit, weight, capacity, item + 1, curr_weight, memo);

        int take = 0;
        if (curr_weight + weight[item] <= capacity) {
            take = profit[item] +
                   dfs(profit, weight, capacity, item, curr_weight + weight[item], memo);
        }

        memo[item][curr_weight] = max(skip, take);

        return memo[item][curr_weight];
    }

    int maximumProfit(vector<int>& profit, vector<int>& weight, int capacity) {
        vector<vector<int>> memo((int)profit.size(), vector<int>(capacity + 1, -1));
        return dfs(profit, weight, capacity, 0, 0, memo);
    }
};
