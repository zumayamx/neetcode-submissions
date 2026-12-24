/*
Input: nums = [3,4,5,6,1,2], target = 1
[3,4,5,6,1,2] = 0 - 5, L + R = = 5 / 2 = 2.5 = 2
 L   M      R

[3,4,5,6,1,2] nums[m] = 5; mid = 5 + 3 = 8 / 2 = 4
       L M R




*/

class Solution {
   public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = (int)nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;

            if (nums[left] <= nums[mid]) {
                if (nums[left] <= target && target < nums[mid]) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            } else {
                if (nums[mid] < target && target <= nums[right]) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
        }

        return -1;
    }
};
