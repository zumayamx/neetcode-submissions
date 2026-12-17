/*
PREFIX SUMS, KEY -> CHANGE THE QUESTION
YOU NEED THE SUBARRAYS WHOSE SUM BE
EQUAL TO GOAL, IF YOU LOOK AT THE PREFIX
SUM FORMULA sum = p[j] - p[i - 1], THAT
SUM IS YOUR GOAL goal = p[j] - p[i - 1],
SO SAY YOUR GOAL IS 6, THE CURRENT
ACUMULATED IS 10, SO 6 = 10 - p[i - 1],
p[i - 1] = 10 - 6 = 4, SO YOU NEED
THAT ACUMULATED TO BE 4, HOW CAN YOU SAVE
THE ACUMULATED SUMS YOU HAVE SEEN BEFORE?
WITH A HASH MAP, BUT WHAT p[i - 1] IS
TELLING US ABOUT THE SUBARRAYS? IF WE ENCOUNTER
THAT VALUE IN OUR HASH MAP THAT MEANS THERE IS
A SUBARRAY FROM i to j THAT SUM IS EQUAL TO
OUR GOAL, ACTUALLY YOU SAVE ALL THE OCURRENCES
OF THAT VALUE, BECAUSE EACH OF THEM IS
TELLING YOU THAT EXISTS AT LEAST ONE SUB
ARRAY THAT SUM IS EQUAL TO GOAL, SO
YOU SUM ALL OCURRENCES OF THEM TO YOU
CURRENT COUNT
*/
class Solution {
   public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        unordered_map<int, int> prefixOcurr = {{0, 1}};

        int prefixSum = 0;
        int count = 0;
        for (int& num : nums) {
            prefixSum += num;
            if (prefixOcurr.contains(prefixSum - goal)) {
                count += prefixOcurr[prefixSum - goal];
            }
            prefixOcurr[prefixSum]++;
        }

        return count;
    }
};