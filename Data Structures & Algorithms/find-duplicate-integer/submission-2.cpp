class Solution {
   public:
    // int getNext(vector<int>& arr, int i) {
    //     // I think I can omit the condition
    //     // to not go out of bounds (i < n)
    //     // because is guaranteed there is
    //     // a cycle in the array, and
    //     // what would we return if i >= n?
    //     // from the perspective of the fast
    //     // pointer.
    //     return arr[i];
    // }
    int findDuplicate(vector<int>& nums) {
        int n = (int)nums.size();
        int slow = 0;
        int fast = 0;

        while (fast < n) {
            // Idk if the helper function works
            // as style of code, because
            // you could do fast = nums[nums[fast]];
            // which is cleaner i think, but
            // with the function you could add
            // a verify contidion to avoid out of
            // bounds
            slow = nums[slow];
            // actually, I'm going to use nums[]
            fast = nums[nums[fast]];
            // fast = getNext(nums, getNext(nums, fast));

            if (slow == fast) {
                int start = 0;
                while (slow != start) {
                    start = nums[start];
                    slow = nums[slow];
                }

                return start;
            }
        }
    }
};
