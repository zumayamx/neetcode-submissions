class Solution {
   public:
    bool dfs(int src, unordered_map<char, unordered_set<char>>& adj, unordered_set<char>& path,
             unordered_set<char>& visited, string& ans) {
        if (path.contains(src)) return false;
        if (visited.contains(src)) return true;
        path.insert(src);

        for (auto& n : adj[src]) {
            if (!dfs(n, adj, path, visited, ans)) return false;
        }

        ans += src;
        visited.insert(src);
        path.erase(src);
        return true;
    }
    string foreignDictionary(vector<string>& words) {
        int n = (int)words.size();
        unordered_map<char, unordered_set<char>> adj;
        for (string& w : words) {
            for (char& c : w) {
                adj[c];
            }
        }

        for (int i = 0; i < n - 1; i++) {
            int p1 = 0, p2 = 0;
            int len1 = (int)words[i].size(), len2 = (int)words[i + 1].size();
            while (p1 < len1 && p2 < len2) {
                if (words[i][p1] != words[i + 1][p2]) {
                    adj[words[i][p1]].insert(words[i + 1][p2]);
                    break;
                }
                p1++;
                p2++;
            }
            if (p2 == len2 && p1 < len1) return "";
        }

        unordered_set<char> path;
        unordered_set<char> visited;
        string ans;

        for (auto& [src, _n] : adj) {
            if (!dfs(src, adj, path, visited, ans)) return "";
        }

        string alphabet;
        for (int k = (int)ans.size() - 1; k >= 0; k--) {
            alphabet += ans[k];
        }

        return alphabet;
    }
};
