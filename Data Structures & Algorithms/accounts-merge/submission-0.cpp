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
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = (int)accounts.size();

        UnionFind* uf = new UnionFind(n);
        unordered_map<string, int> mailAccounts;

        int groups = n;
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < (int)accounts[i].size(); j++) {
                if (mailAccounts.contains(accounts[i][j])) {
                    if (uf->unionSets(mailAccounts[accounts[i][j]], i)) groups--;
                }
                mailAccounts[accounts[i][j]] = i;
            }
        }

        vector<vector<string>> byMaster(n);
        for (auto& [m, a] : mailAccounts) {
            int master = uf->find(a);
            byMaster[master].push_back(m);
        }

        for (auto& m : byMaster) {
            sort(m.begin(), m.end());
        }

        vector<vector<string>> res;
        for (int m = 0; m < (int)byMaster.size(); m++) {
            if (!byMaster[m].empty()) {
                vector<string> acc;
                acc.push_back(accounts[m][0]);
                acc.insert(acc.end(), byMaster[m].begin(), byMaster[m].end());
                res.push_back(acc);
            }
        }

        return res;
    }
};