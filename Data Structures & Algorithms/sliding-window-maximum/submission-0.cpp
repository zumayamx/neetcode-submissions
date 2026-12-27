// TIME COMPLEXITY
// We are iterating over all numbers that is n
// then for each number we are pushing it that 
// is log(n) and possibly removing some elements
// from the heap that is log(n) too. Overall
// time complexity O n * log(n).

// SPACE COMPLEXITY
// In the worst case the heap will contain
// all elements from nums so O(n)

class Solution {
   public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = (int)nums.size();

        // Initialize our max heap, to get the maximum
        // element in each step.
        priority_queue<pair<int, int>> maxHeap;  // n, idx

        vector<int> ans;
        int left = 0;
        for (int right = 0; right < n; right++) {
            // We push the current number to our
            // heap.
            maxHeap.push({nums[right], right});

            // If we have a window of length k.
            if (right - left + 1 == k) {
                // First we remove the max elements
                // that possibly are out of our
                // current window.
                while (maxHeap.top().second < left) maxHeap.pop();

                // Add the current max to our window
                // and move our left pointer.
                ans.push_back(maxHeap.top().first);
                left++;
            }
        }

        return ans;
    }
};
