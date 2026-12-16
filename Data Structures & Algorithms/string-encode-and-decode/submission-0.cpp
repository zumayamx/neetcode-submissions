class Solution {
   public:
    string encode(vector<string>& strs) {
        string ans;
        for (string& s : strs) {
            ans += to_string((int)s.size()) + "#" + s;
        }
        return ans;
    }

    vector<string> decode(string s) {
        int sLen = (int)s.size();
        vector<string> ans;

        int i = 0;
        while (i < sLen) {
            int j = i;
            while (s[j] != '#') j++;

            int len = stoi(s.substr(i, j - i));
            ans.push_back(s.substr(j + 1, len));
            i = j + 1 + len;
        }

        return ans;
    }
};
