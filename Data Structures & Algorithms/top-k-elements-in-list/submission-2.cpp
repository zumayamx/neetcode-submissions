class Solution {
   public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int& n : nums) {
            freq[n]++;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>> maxHeap;

        for (auto [n, f] : freq) {
            maxHeap.push({f, n});
        }

        vector<int> ans;
        while (k > 0) {
            auto [_f, n] = maxHeap.top();
            maxHeap.pop();
            ans.push_back(n);
            k--;
        }

        return ans;
    }
};
