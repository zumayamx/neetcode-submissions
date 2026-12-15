class Solution {
   public:
    string longestPalindrome(string s) {
        int sLen = (int)s.size();

        pair<int, int> idx = {0, 1};
        for (int i = 0; i < sLen; i++) {
            int L = i - 1, R = i + 1;
            while (L >= 0 && R < sLen && s[L] == s[R]) {
                if (idx.second < R - L + 1) {
                    idx = make_pair(L, R - L + 1);
                }
                L--;
                R++;
            }

            L = i, R = i + 1;
            while (L >= 0 && R < sLen && s[L] == s[R]) {
                if (idx.second < R - L + 1) {
                    idx = make_pair(L, R - L + 1);
                }
                L--;
                R++;
            }
        }

        return s.substr(idx.first, idx.second);
    }
};
