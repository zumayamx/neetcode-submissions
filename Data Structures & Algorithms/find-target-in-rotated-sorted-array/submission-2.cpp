/*
Two halves:
- The large numbers half
- The small numbers half

You need to know in which half
you are, to capture the correct
search range.

At the begin, I though you could
omit the verification of which
half you are, because at the end
you are updating your search range
respecting to you middle value, but
then I notice it that couldn't be
correct, because with an input

a = 6,5,1,2,3,4, t = 5

the middle value is 1, so compare only by
range, like left <= target <= mid, don't
make sense because 6 <= 5 <= 1, you are not
capturing the range correclty.
*/

class Solution {
   public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = static_cast<int>(nums.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;

            // large numbers half
            if (nums[left] <= nums[mid]) {
                // if we are in the large numbers half
                // it makes sense to compare with our
                // left-most element, because we are
                // the number is in the range left to mid - 1
                if (nums[left] <= target && target < nums[mid]) {
                    right = mid - 1;
                }
                // the number is the range mid to right
                else {
                    left = mid + 1;
                }
            }
            // small numbers half
            else {
                // the same logic applies here, it makes sense
                // compare with your right-most element when you are
                // in the small numbers half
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
