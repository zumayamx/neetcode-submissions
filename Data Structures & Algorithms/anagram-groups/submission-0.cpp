class Solution {
   public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;

        for (string& w : strs) {
            array<int, 26> freq{};
            for (char& c : w) {
                freq[c - 'a']++;
            }
            string key;
            for (int& f : freq) key += (to_string(f) + "#");
            groups[key].push_back(w);
        }

        vector<vector<string>> ans;
        for (auto [_key, group] : groups) {
            ans.push_back(group);
        }

        return ans;
    }
};
