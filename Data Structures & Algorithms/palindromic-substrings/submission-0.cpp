class Solution {
   public:
    int countSubstrings(string s) {
        int sLen = (int)s.size();
        
        int count = 0;
        for (int i = 0; i < sLen; i++) {
            int L = i, R = i;
            while (L >= 0 && R < sLen && s[L] == s[R]) {
                count++;
                L--;
                R++;
            }

            L = i, R = i + 1;
            while (L >= 0 && R < sLen && s[L] == s[R]) {
                count++;
                L--;
                R++;
            }
        }

        return count;
    }
};
