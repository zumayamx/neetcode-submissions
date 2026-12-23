class Solution {
   public:
    int maxFrequency(vector<int>& nums, int k) {
        int countK = 0;
        for (int n : nums) {
            if (n == k) countK++;
        }

        int maxFreq = 0;
        for (int i = 1; i <= 50; i++) {
            if (i == k) continue;
            int count = 0;
            for (int n : nums) {
                if (n == i) count++;
                if (n == k) count--;

                if (count < 0) count = 0;

                maxFreq = max(maxFreq, countK + count);
            }
        }

        return maxFreq;
    }
};