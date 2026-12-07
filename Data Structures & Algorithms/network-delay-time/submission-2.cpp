class Solution {
   public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);

        for (vector<int>& t : times) {
            // build cost, dest pair
            pair<int, int> cn = {t[2], t[1]};
            // push that connection
            adj[t[0]].push_back(cn);
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, k});

        int minCost = 0;
        unordered_set<int> visited;
        while ((int)visited.size() < n && !minHeap.empty()) {
            auto [currCost, currNode] = minHeap.top();
            minHeap.pop();

            if (visited.contains(currNode)) continue;
            visited.insert(currNode);
            minCost = currCost;

            for (auto& [cost, n] : adj[currNode]) {
                if (!visited.contains(n)) {
                    minHeap.push({currCost + cost, n});
                }
            }

            // I think this condition
            // if necessary for the
            // correct compute of minCost
            // but no for the shortest
            // asignation, if fact shortest
            // is not neccesary for this
            // problem. In fact I think use a
            // vector to track visited
            // nodes is not correct here
            // because if we keep in mind
            // that when we visited all nodes
            // and the algorithm guarantee
            // the shortest path to each node
            // with the minimum cost
            // the real end condition could
            // be when we visited all nodes
            // to don't enter with tricky conditions
            // in that way we only care about
            // to update minCost, but
            // we need to care about minHeap
            // either way, to avoid infinite
            // loops, because the first condition (!toVisit.empty())
            // ensures that once we have visited all
            // but we have remaining nodes
            // in the minHeap, that means that remaining
            // nodes won't improve our minCost
            // because the algorithm itself guarantees
            // to find the shortest path with
            // the minimum cost (I need to confirm if that
            // afirmation is true), and the second one
            // (!minHeap.empty) guarantes once we have
            // not reaining nodes but we haven't visited all
            // nodes yet, that means some nodes are unreacheable
            // so we return -1;
            // we change the structure, from toVisit to visited
        }

        return (int)visited.size() == n ? minCost : -1;
    }
};
