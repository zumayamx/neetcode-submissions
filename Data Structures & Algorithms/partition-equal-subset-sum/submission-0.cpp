class Solution {
   public:
    bool dfs(vector<int>& nums, int& target, int item, int sum) {
        if (item >= (int)nums.size()) return false;
        if (sum == target) return true;
        if (sum > target) return false;

        return dfs(nums, target, item + 1, sum + nums[item]) || dfs(nums, target, item + 1, sum);
    }

    bool canPartition(vector<int>& nums) {
        int totalSum = 0;
        for (int& n : nums) {
            totalSum += n;
        }

        if (totalSum % 2 != 0) return false;

        int target = totalSum / 2;

        return dfs(nums, target, 0, 0);
    }
};
