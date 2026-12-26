class Solution {
   public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        unordered_map<int, int> freq = {{0, 1}};

        int prefixSum = 0;
        int ans = 0;
        for (int n : nums) {
            prefixSum += n;
            if (freq.contains(prefixSum - goal)) {
                ans += freq[prefixSum - goal];
            }
            freq[prefixSum]++;
        }
        return ans;
    }
};