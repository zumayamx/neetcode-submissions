// THINK IN TERMS
// OF WHAT ELEMENT YOU WANT
// TO CONVERT TO K, THERE
// ARE THREE CASES
// THE ELEMENT SELECTED IS CONVERTED TO K = +1
// THE ELEMENT THAT WAS ALREADY K = -1 BECAUSE IT IS LOST
// THE ELEMENT NOT SELECTED AND NOT WAS K = 0, BECAUSE
// IS NOT CONVERTED TO K AND IT WASN'T K ALREADY, SO IT
// DOES NOT AFFECT TO OUR SUM, WE NEED TO
// FIND THAT SUBARRAY WITH THE MAXIMUM SUM
// nums[i] CAN TAKE A VALUE FROM 1 - 50
// SO WE NEED TO SELECT ALL OF THEM
// AS "CONVERT TO K NUMBER" AND RUN KANADES OVER
// THESE, BASICALLY THE MAX FREQ IS
// EQUAL TO THE INITIAL K's PLUS THE GAINS
// THAT KANADES GAVE US.

class Solution {
   public:
    int maxFrequency(vector<int>& nums, int k) {
        int countK = 0;
        for (int num : nums) {
            if (num == k) countK++;
        }

        int res = 0;
        for (int i = 1; i <= 50; i++) {
            if (i == k) continue;
            int count = 0;
            for (int num : nums) {
                if (num == i) count++;
                if (num == k) count--;
                count = max(count, 0);
                res = max(res, countK + count);
            }
        }

        return res;
    }
};