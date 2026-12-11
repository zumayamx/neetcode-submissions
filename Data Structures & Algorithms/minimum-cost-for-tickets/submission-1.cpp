class Solution {
   public:
    int helper(vector<int>& days, int dayIdx, int duration) {
        int untilDay = days[dayIdx] + duration;
        while (dayIdx < (int)days.size() && days[dayIdx] < untilDay) dayIdx++;
        return dayIdx;
    }
    int dfs(vector<int>& days, vector<int>& costs, int dayIdx, vector<int>& memo) {
        if (dayIdx >= (int)days.size()) return 0;
        if (memo[dayIdx] != -1) return memo[dayIdx];

        int newDayIdx = helper(days, dayIdx, 1);
        int take1 = costs[0] + dfs(days, costs, newDayIdx, memo);

        newDayIdx = helper(days, dayIdx, 7);
        int take2 = costs[1] + dfs(days, costs, newDayIdx, memo);

        newDayIdx = helper(days, dayIdx, 30);
        int take3 = costs[2] + dfs(days, costs, newDayIdx, memo);

        memo[dayIdx] = min({take1, take2, take3});

        return memo[dayIdx];
    }

    int mincostTickets(vector<int>& days, vector<int>& costs) {
        vector<int> memo((int)days.size(), -1);
        return dfs(days, costs, 0, memo);
    }
};