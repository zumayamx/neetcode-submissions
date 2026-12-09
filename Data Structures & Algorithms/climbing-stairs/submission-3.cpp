class Solution {
   public:
    int climbStairs(int n) {
        vector<int> dp = {1, 1};
        n = n - 2;
        while (n >= 0) {
            int nr = dp[0] + dp[1];
            dp[0] = dp[1];
            dp[1] = nr;
            n--;
        }
        
        return dp[1];
    }
};
