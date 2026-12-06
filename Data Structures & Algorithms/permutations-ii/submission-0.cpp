class Solution {
   public:
    vector<vector<int>> helper(int i, vector<int>& nums) {
        if (i == (int)nums.size()) return {{}};

        vector<vector<int>> currPerms = helper(i + 1, nums);
        vector<vector<int>> newPerms;

        for (vector<int>& p : currPerms) {

            // THE APROACH IS SIMILAR TO SUBSETS WITH DUPLICATES
            // BASICALLY TO AVOID GENERATE DUPLICATE THINGS
            // YOU NEED TO AVOID DUPLICATE NUMBERS IN THE ARRAY
            // IN THIS EXAMPLE, WE ARE AVOIDING ALL DUPLICATES
            // IN EACH PERMUTATION OF OUR ARRAY, IS IMPORTANT
            // TO SORT THE INPUT ARRAY FIRST TO GET ALL DUPLICATE
            // NUMBERS ADYACENT.
            int last = -1;
            for (int k = 0; k < (int)p.size(); k++) {
                if (p[k] == nums[i]) last = k;
            }

            for (int j = last + 1; j <= (int)p.size(); j++) {
                vector<int> cPerm = p;
                cPerm.insert(cPerm.begin() + j, nums[i]);
                newPerms.push_back(cPerm);
            }
        }

        return newPerms;
    }
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        return helper(0, nums);
    }
};