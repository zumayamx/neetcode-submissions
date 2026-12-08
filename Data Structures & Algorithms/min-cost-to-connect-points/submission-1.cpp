class Solution {
   public:
    int getMin(vector<int>& dist, vector<bool>& visited) {
        int idx = 0;
        int min = INT_MAX;
        for (int i = 0; i < (int)dist.size(); i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                idx = i;
            }
        }
        return idx;
    }
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = (int)points.size();

        vector<int> dist(n, INT_MAX);
        vector<bool> visited(n);
        dist[0] = 0;

        int minCost = 0;
        for (int i = 0; i < n; i++) {
            int minIdx = getMin(dist, visited);
            // cout << "MIN IDX: " << minIdx << endl;
            minCost += dist[minIdx];
            visited[minIdx] = true;

            for (int j = 0; j < n; j++) {
                // KEY, YOU NEED TO UPDATE DISTANCES
                // ONLY IF THE NEW DISTANCE COMPUTED IS LESS
                // THAN OTHER DISTANCE ALREADY COMPUTED
                // BECAUSE REMEMBER, THIS WORKS
                // BY SELECTING THE MINIMUM DISTANCE TO CONNECT
                // A GIVEN NODE, NOT SELECT A MINIMUM DISTANCE
                // FROM THE NODE WHERE I AM LOCATED
                if (!visited[j]) {
                    dist[j] = min(dist[j], abs(points[minIdx][0] - points[j][0]) +
                                               abs(points[minIdx][1] - points[j][1]));
                }
            }

            // cout << "DIST VECTOR: ";
            // for (auto& e : dist) {
            //     cout << e << " ";
            // }
        }

        return minCost;
    }
};
