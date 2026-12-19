// THE KEY IDEA IS TO THINK
// HOW EXTEND AREAS FORWARD
// AND BACKWARDS AND HOW
// AN STACK CAN HELP HERE
// BASICALLY, YOU TAKE
// A BAR AND EXTEND IT
// FORWARD UNTIL ITS
// HEIGHT IS LESS THAN THE
// NEXT BAR YOU COMPUTE THE AREA
// OF THAT BAR AND WORK "BACKWARDS"
// BECAUSE THE HEIGHT YOU JUST
// REACHED COULD BE EXTENDED
// BACKWARDS UNTIL THE TOP
// HEIGHT OF THE STACK IS
// THAN OUR CURRENT HEIGHT,
// NOW, SINCE YOU WORK BACKWARDS
// YOU NEED TO UDATE THE INDEX
// TOO, TO COMPUTE CORRECT AREAS.

// AT THE END, IS POSSIBLE
// TO HAVE SOME BARS IN OUR
// STACK LEFT, THAT MEANS
// THAT BARS COULD HAVE BEEN
// EXTENDED UNTIL THE END
// SO YOU SIMPLE COMPUTE ITS AREA
// TACKING THE TOTAL ELEMENTS
// AS WIDTH.

class Solution {
   public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();

        int maxArea = 0;
        stack<pair<int, int>> stk;  // pair idx, height

        for (int i = 0; i < n; i++) {
            int start = i;
            while (!stk.empty() && heights[i] < stk.top().second) {
                maxArea = max(maxArea, stk.top().second * (i - stk.top().first));
                start = stk.top().first;
                stk.pop();
            }
            stk.push(make_pair(start, heights[i]));
        }

        while (!stk.empty()) {
            maxArea = max(maxArea, stk.top().second * (n - stk.top().first));
            stk.pop();
        }

        return maxArea;
    }
};
