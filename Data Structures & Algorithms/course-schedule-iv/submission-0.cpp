class Solution {
   public:
   // I NEED TO REVIEW THIS RECURSION FUNCTION
    unordered_set<int> dfs(int src, vector<vector<int>>& adj,
                           unordered_map<int, unordered_set<int>>& cd) {
        if (cd.contains(src)) {
            return cd[src];
        }

        unordered_set<int> reachable;
        for (int n : adj[src]) {
            reachable.insert(n);
            auto sub = dfs(n, adj, cd);
            reachable.insert(sub.begin(), sub.end());
        }

        return cd[src] = reachable;
    }

    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites,
                                     vector<vector<int>>& queries) {
        vector<vector<int>> adj(numCourses);

        for (int i = 0; i < (int)prerequisites.size(); i++) {
            int src = prerequisites[i][0];
            int dst = prerequisites[i][1];
            adj[src].push_back(dst);
        }

        unordered_map<int, unordered_set<int>> courseDependences;
        for (int n = 0; n < numCourses; n++) {
            dfs(n, adj, courseDependences);
        }

        vector<bool> ans;
        for (int q = 0; q < (int)queries.size(); q++) {
            ans.push_back(courseDependences[queries[q][0]].contains(queries[q][1]));
        }

        return ans;
    }
};