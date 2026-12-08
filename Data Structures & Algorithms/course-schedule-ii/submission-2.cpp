// TOPOLOGICAL SORT APPROACH
// KEEP IN MIND THAT THERE MAY
// BE SEPARATED GRAPHS, THAT
// IS SEPARATED COMPONENTS

class Solution {
   public:
    bool dfs(int src, vector<vector<int>>& adj, unordered_set<int>& visited,
             unordered_set<int>& path, vector<int>& ans) {
        if (path.contains(src)) return false;
        // KEEP IN MIND THIS TRUE, BECAUSE
        // IS A WAY TO SAY I HAVE VISITED
        // THIS NODE BEFORE AND IT DOESN'T
        // HAVE CYCLES SO IS FINE.
        if (visited.contains(src)) return true;
        path.insert(src);
        visited.insert(src);

        for (int& s : adj[src]) {
            if (!dfs(s, adj, visited, path, ans)) return false;
        }

        // WE ADD THE NODE ONLY AFTER
        // ITS DESCENDANTS
        ans.push_back(src);
        path.erase(src);

        return true;
    }

    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (int i = 0; i < (int)prerequisites.size(); i++) {
            int src = prerequisites[i][0];
            int dst = prerequisites[i][1];
            adj[src].push_back(dst);
        }

        unordered_set<int> path;
        unordered_set<int> visited;
        vector<int> ans;

        for (int i = 0; i < numCourses; i++) {
            if (!dfs(i, adj, visited, path, ans)) return {};
        }

        return ans;
    }
};
