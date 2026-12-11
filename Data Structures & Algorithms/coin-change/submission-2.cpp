// MEMO APPROACH

class Solution {
   public:
    int dfs(vector<int>& coins, int& amount, int curr_amount, int curr_coin,
            vector<vector<int>>& memo) {
        if (curr_coin >= (int)coins.size()) {
            return (curr_amount == amount) ? 0 : INT_MAX;
        }

        if (memo[curr_coin][curr_amount] != -1) return memo[curr_coin][curr_amount];

        int skip = dfs(coins, amount, curr_amount, curr_coin + 1, memo);

        int take = INT_MAX;
        if (coins[curr_coin] <= amount - curr_amount) {
            int res = dfs(coins, amount, curr_amount + coins[curr_coin], curr_coin, memo);
            if (res != INT_MAX) {
                take = 1 + res;
            }
        }

        memo[curr_coin][curr_amount] = min(skip, take);
        return memo[curr_coin][curr_amount];
    }

    int coinChange(vector<int>& coins, int amount) {
        vector<vector<int>> memo((int)coins.size(), vector<int>(amount + 1, -1));
        int ans = dfs(coins, amount, 0, 0, memo);
        if (ans == INT_MAX) return -1;
        return ans;
    }
};
