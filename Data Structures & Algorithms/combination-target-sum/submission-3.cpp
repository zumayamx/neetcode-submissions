class Solution {
   public:
    void helper(int i, vector<int>& nums, vector<vector<int>>& combinations, vector<int>& curr,
                int rem) {
        if (rem < 0) return;
        if (i == (int)nums.size()) return;

        if (rem == 0) {
            combinations.push_back(curr);
            return;
        }

        curr.push_back(nums[i]);
        helper(i, nums, combinations, curr, rem - nums[i]);

        curr.pop_back();
        helper(i + 1, nums, combinations, curr, rem);
    }

    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        vector<vector<int>> combinations;
        vector<int> curr;

        helper(0, nums, combinations, curr, target);

        return combinations;
    }
};
