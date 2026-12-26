class Solution {
   public:
    bool checkInclusion(string s1, string s2) {
        int s1Len = (int)s1.size(), s2Len = (int)s2.size();
        if (s1Len > s2Len) return false;

        array<int, 26> s1Freq{};
        for (char& c : s1) {
            s1Freq[c - 'a']++;
        }

        for (int f : s1Freq) std::cout << f << ' ';
        std::cout << '\n';

        array<int, 26> s2Freq{};
        int left = 0, right = 0;
        while (right < s2Len) {
            s2Freq[s2[right] - 'a']++;
            if (right - left + 1 == s1Len) {
                // for (int f : s2Freq) std::cout << f << ' ';
                // std::cout << '\n';
                if (s2Freq == s1Freq) return true;
                s2Freq[s2[left] - 'a']--;
                left++;
            }
            right++;
        }

        return false;
    }
};
