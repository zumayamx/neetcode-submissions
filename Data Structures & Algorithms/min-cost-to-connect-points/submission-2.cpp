class UnionFind {
   private:
    unordered_map<int, int> parent;
    unordered_map<int, int> rank;

   public:
    UnionFind(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int find(int a) {
        int p = parent[a];
        while (p != parent[p]) {
            parent[p] = parent[parent[p]];
            p = parent[p];
        }
        return p;
    }

    bool unionSets(int a, int b) {
        int p1 = find(a);
        int p2 = find(b);

        if (p1 == p2) return false;

        if (rank[p1] > rank[p2]) {
            parent[p2] = p1;
        } else if (rank[p1] < rank[p2]) {
            parent[p1] = p2;
        } else {
            parent[p1] = p2;
            rank[p2]++;
        }

        return true;
    }
};

class Solution {
   public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = (int)points.size();
        UnionFind uf(n);

        vector<vector<int>> edges;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dist = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                edges.push_back({dist, i, j});
            }
        }

        sort(edges.begin(), edges.end());

        // for (auto& e : edges)
        // {
        //     cout << "dist: " << e[0] << " from: " << e[1] << " to: " << e[2] << endl;
        // }

        int minCost = 0;
        for (int i = 0; i < (int)edges.size(); i++) {
            if (uf.unionSets(edges[i][1], edges[i][2])) {
                minCost += edges[i][0];
            }
        }

        return minCost;
    }
};
