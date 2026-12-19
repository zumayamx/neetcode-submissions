/*
THINK ABOUT HOW YOU CAN CREATE CAR FLEETS
YOU NEED TO KNOW IF ONE CAR GOING TO
COLIDE WITH THE CAR AHEAD OF IT, YOU CAN
DO THAT TAKING THE TARGET AND ITS
SPEEDS, IF THE TIME OF THE FIRST CAR TO
REACH THE TARGET IS LESS THAN EQUAL TO
THE TIME OF THE SECOND (AHEAD) CAR, THEN
THEY EVENTUALLY COLLIDE WITH EACH OTHER IN
SOME POINT AND THEN BOTH REACH THE TARGET
AT THE SAME TIME, THAT IS A CAR FLEET
A GROUP, YOU NEED TO SORT THE POSITIONS
ARRAY, BECAUSE A CAR IS GOING TO
COLLIDITE POSSIBLY WITH THE CAR AHEAD OF
IT FIRST, NOT THE TWO AHEAD OR THE THIRD
AHEAD.

WE ITERATE THE ARRAY FROM RIGHT TO LEFT
BECAUSE, IS EASY TO COMPUTE THE COLLISIONS
IN THAT WAY, WE TAKE THE LAST CAR (THE MOST NEAR TO THE TARGET)
AND CHECK IF THE CAR BEHIND IS GOING TO COLLIDE
WITH THIS, IF THAT IS THEN IN SOME POINT
BOTH GOING TO CREATE A CAR FLEET, IF NOT
WE INSERT THE CAR BEHIND AND CONTINUE CHECKING
IF THE CARS BEHIND GONING TO COLLIDE WHIT THIS
AND SO ON, IN THAT WAY WE ARE CREATING CAR FLEETS
(GROUPS) AND SIMPLY RETURN THE LENGTH OF
THE STACK.

*/

class Solution {
   public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = (int)position.size();

        vector<pair<int, int>> cars;
        for (int i = 0; i < n; i++) {
            cars.push_back(make_pair(position[i], speed[i]));
        }

        sort(cars.begin(), cars.end());

        stack<pair<int, int>> stk;
        stk.push(cars[n - 1]);

        for (int i = n - 2; i >= 0; i--) {
            double t1 = (double)(target - stk.top().first) / stk.top().second;
            double t2 = (double)(target - cars[i].first) / cars[i].second;

            if (t2 > t1) {
                stk.push(cars[i]);
            }
        }

        return stk.size();
    }
};
