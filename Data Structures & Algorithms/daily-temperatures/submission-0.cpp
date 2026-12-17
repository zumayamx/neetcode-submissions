/*
KEY, THINK IN TERMS OF STACK
YOU SAVE THE TEMPERATURES IN THE STACK
AS YOU GOING TO ITERATING OVER THE
LIST, EACH TIME YOU CHECK IF
THE CURRENT TEMPERATURE IS GREATER THAN
THE TOP OF YOUR STACK THAN MEANS A WARMER
TEMPERATURE, I THINK I NEED TO SAVE
THE INDEX OF THE TEMPARATURE
TO KNOW AT WHAT INDEX TO WRITE AND
COMPUTE THE DIFFERENCE OF DAYS
*/
class Solution {
   public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = (int)temperatures.size();
        stack<pair<int, int>> stk;

        vector<int> ans(n);
        for (int idx = 0; idx < n; idx++) {
            int currTemp = temperatures[idx];
            while (!stk.empty() && currTemp > stk.top().first) {
                auto& [_temp, i] = stk.top();
                stk.pop();
                ans[i] = idx - i;
            }
            stk.push(make_pair(currTemp, idx));
        }

        return ans;
    }
};
