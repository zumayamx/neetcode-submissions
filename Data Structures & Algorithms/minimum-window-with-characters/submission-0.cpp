class Solution {
   public:
    string minWindow(string s, string t) {
        if (t.empty()) return "";

        unordered_map<char, int> freqT;
        for (char c : t) {
            freqT[c]++;
        }

        // Note, we have two variables to track
        // the characters that we have and the
        // characters that we need, the map saves
        // frecuency to it's not neccesary to count
        // all characters we have, is a way to say
        // ok from this character we have all the
        // ocurrences so we mark it as completed.
        int have = 0, need = (int)freqT.size();

        // Now, we traverse through string s
        // updating our current window.
        unordered_map<char, int> currFreq;
        pair<int, int> resIdx = {-1, -1};
        int resLen = INT_MAX;
        int l = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            // Take the current char and uptate its frequency
            // in our current window.
            char c = s[r];
            currFreq[c]++;

            // If this character appears in t and the current
            // frequency of it is exactly equal to the neccesary
            // frequency, we update our have variable, is like
            // markining it as completed, in this way we avoid
            // to re-compare char by char every time we have
            // a character that appears in t.
            if (freqT.contains(c) && currFreq[c] == freqT[c]) {
                have++;
            }

            // If have and need are equal, that means
            // we have all characters from t in this window
            // to potentially update our result, trying to shrinking
            // our current window.
            while (have == need) {
                // If the len of the current substring
                // (our current window) is less than
                // our result, we update our result
                // pointers.
                if (r - l + 1 < resLen) {
                    resIdx.first = l;
                    resIdx.second = r;
                    resLen = r - l + 1;
                }

                // Now we try to shrink our window
                // to potentially get a substring
                // with a shorter length, we remove
                // a char from the left bound and
                // check if that char appears in t
                // if it appears then we check if
                // its current frequency is not
                // equal to the neccesary frequency
                // that means we don't meet the
                // neccesary character frequency, so
                // we unmark it.
                currFreq[s[l]]--;
                if (freqT.contains(s[l]) && currFreq[s[l]] < freqT[s[l]]) {
                    have--;
                }
                l++;
            }
        }

        return resIdx.first != -1 ? s.substr(resIdx.first, resLen) : "";
    }
};
