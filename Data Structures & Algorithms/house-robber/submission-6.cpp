class Solution {
   public:
    int rob(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 1) return nums[0];
        vector<int> dp = {max(nums[n - 2], nums[n - 1]), nums[n - 1]};
        n = n - 3;

        while (n >= 0) {
            int maxProfit = max(nums[n] + dp[1], dp[0]);
            dp[1] = dp[0];
            dp[0] = maxProfit;
            n--;
        }

        return dp[0];
    }
};
