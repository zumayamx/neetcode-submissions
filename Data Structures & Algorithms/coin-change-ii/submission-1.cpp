// LEARN HOW TO MAKE MEMO WITH
// A VECTOR
class Solution {
   public:
    int dfs(vector<int>& coins, int& amount, int curr_amount, int curr_coin,
            unordered_map<string, int>& memo) {
        if (curr_coin >= (int)coins.size() || curr_amount > amount) {
            return (curr_amount == amount) ? 1 : 0;
        }
        string key = to_string(curr_coin) + "_" + to_string(curr_amount);
        if (memo.contains(key)) return memo[key];

        memo[key] = dfs(coins, amount, curr_amount + coins[curr_coin], curr_coin, memo) +
                    dfs(coins, amount, curr_amount, curr_coin + 1, memo);

        return memo[key];
    }
    int change(int amount, vector<int>& coins) {
        unordered_map<string, int> memo;
        return dfs(coins, amount, 0, 0, memo);
    }
};
