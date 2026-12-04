class Solution {
   public:
    void helper(int i, vector<int>& nums, vector<vector<int>>& subsets, vector<int>& currSubset) {
        if (i == (int)nums.size()) {
            subsets.push_back(currSubset);
            return;
        }

        currSubset.push_back(nums[i]);
        helper(i + 1, nums, subsets, currSubset);

        currSubset.pop_back();

        while (i + 1 < (int)nums.size() && nums[i] == nums[i + 1]) i++;
        helper(i + 1, nums, subsets, currSubset);
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        vector<vector<int>> subsets;
        vector<int> currSubset;
        helper(0, nums, subsets, currSubset);

        return subsets;
    }
};
