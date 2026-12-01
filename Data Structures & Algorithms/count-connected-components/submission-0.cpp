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

    int unionSets(int a, int b) {
        int p1 = find(a);
        int p2 = find(b);

        if (p1 == p2) return false;

        if (rank[p1] > rank[p2]) {
            parent[p2] = p1;
        } else if (rank[p2] > rank[p1]) {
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
    int countComponents(int n, vector<vector<int>>& edges) {
        int groups = n;
        UnionFind* uf = new UnionFind(n);

        for (auto& e : edges) {
            if (uf->unionSets(e[0], e[1])) groups--;
        }

        return groups;
    }
};
