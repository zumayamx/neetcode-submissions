class Solution {
   public:
    vector<vector<int>> helper(int i, vector<int>& nums) {
        if (i == (int)nums.size()) {
            return {{}};
        }

        vector<vector<int>> currPerms = helper(i + 1, nums);
        vector<vector<int>> newPerms;

        for (vector<int>& p : currPerms) {
            for (int j = 0; j <= (int)p.size(); j++) {
                // You have to create a copy of the current perm
                // because that copy is unique and new.
                vector<int> cPerm = p;
                cPerm.insert(cPerm.begin() + j, nums[i]);
                newPerms.push_back(cPerm);
            }
        }

        return newPerms;
    }
    vector<vector<int>> permute(vector<int>& nums) { return helper(0, nums); }
};
