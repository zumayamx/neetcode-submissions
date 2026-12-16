class Solution {
   public:
    bool isValid(string s) {
        unordered_map<char, char> match = {
            {')', '('},
            {'}', '{'},
            {']', '['},
        };

        stack<char> stk;
        for (char& c : s) {
            if (match.contains(c)) {
                if (stk.empty()) return false;
                if (match[c] != stk.top()) return false;
                stk.pop();
            } else {
                stk.push(c);
            }
        }

        return stk.empty();
    }
};
