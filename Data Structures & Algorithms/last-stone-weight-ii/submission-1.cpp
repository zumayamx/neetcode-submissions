// MEMO APPROACH

class Solution {
   public:
    int dfs(vector<int>& stones, int& target, int curr_weight, int stone,
            vector<vector<int>>& memo) {
        if (curr_weight >= target || stone >= (int)stones.size()) {
            return abs(curr_weight - (target - curr_weight));
        }

        if (memo[stone][curr_weight] > -1) return memo[stone][curr_weight];

        memo[stone][curr_weight] =
            min(dfs(stones, target, curr_weight + stones[stone], stone + 1, memo),
                dfs(stones, target, curr_weight, stone + 1, memo));

        return memo[stone][curr_weight];
    }

    int lastStoneWeightII(vector<int>& stones) {
        int totalWeight = 0;
        for (int& w : stones) {
            totalWeight += w;
        }

        vector<vector<int>> memo(stones.size(), vector<int>(totalWeight + 1, -1));

        return dfs(stones, totalWeight, 0, 0, memo);
    }
};