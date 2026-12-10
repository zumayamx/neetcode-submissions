// MEMOIZATION APPROACH

class Solution {
    int dfs(vector<int>& nums, int& target, int item, int sum, unordered_map<string, int>& memo) {
        if (item >= (int)nums.size()) {
            return (sum == target) ? 1 : 0;
        }
        string key = to_string(item) + "_" + to_string(sum);
        if (memo.contains(key)) return memo[key];

        memo[key] = dfs(nums, target, item + 1, sum + nums[item], memo) +
                    dfs(nums, target, item + 1, sum - nums[item], memo);

        return memo[key];
    }

   public:
    int findTargetSumWays(vector<int>& nums, int target) {
        unordered_map<string, int> memo;
        return dfs(nums, target, 0, 0, memo);
    }
};
