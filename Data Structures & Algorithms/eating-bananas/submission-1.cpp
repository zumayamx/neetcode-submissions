class Solution {
   public:
    long long helper(vector<int>& piles, int& max_hours, int rate) {
        long long hours = 0;
        for (int p : piles) {
            hours += (p + rate - 1) / rate;
        }
        // cout << "hours: " << hours << endl;
        return hours;
    }

    int minEatingSpeed(vector<int>& piles, int h) {
        int right = 0;  // max value
        for (int& p : piles) {
            right = max(right, p);
        }

        int left = 1;
        long long hours = 0;
        int min_rate = INT_MAX;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            hours = helper(piles, h, mid);

            if (hours <= h) {
                min_rate = min(min_rate, mid);
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }

        return min_rate;
    }
};
