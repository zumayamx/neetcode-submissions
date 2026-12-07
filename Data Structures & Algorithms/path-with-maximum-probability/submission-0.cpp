// I think one approach could be
// Dijstra but using a maxHeap
// to select the connection with the
// maximum probability.

// Another thing that comes to mi mind
// is that, we need to compute the
// max prob for all nodes, that means
// we cannot stop the algorithm at
// the time we reach the end_node becase
// that not guarantee we have computed
// the maximum probability for all paths
// to that node (well Djstra works in such way)
// we uptate the maximun probability for
// a given node only if the probabily
// computed is greater than the current
// prob to reach that node, but actually
// I think that is not necessary because
// the way the algorithm works is by finding
// the shortest path with the max probability
// so I think we only care about to update
// that probability until all nodes are
// visited.

// But with that said, I think we don't need
// to compute for all nodes, we only compute
// until we reach the end node because that
// guarantees we reach the node with
// the highest probability (I need to confirm that)
// becuase in a case 1->2 (.2) 1->3 (1) 2->4 (2) 3->4 (5)
// start = 1, end = 4. I think that is not correct

// With help of AI: Las probabilidades están entre 0 y 1, así que al multiplicar un camino por una
// // arista nunca sube. Esa es la propiedad que hace que Dijkstra funcione aquí.

class Solution {
   public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb,
                          int start_node, int end_node) {
        vector<vector<pair<int, double>>> adj(n);
        for (int i = 0; i < (int)edges.size(); i++) {
            int from = edges[i][0], to = edges[i][1];
            // Peso Pluma reference hehe!
            double p = succProb[i];
            adj[from].push_back({to, p});
            adj[to].push_back({from, p});
        }

        priority_queue<pair<double, int>> maxHeap;
        maxHeap.push({1.0, start_node});

        // I think is necessary to have this
        // best vector, because at the end
        // we want to check if we were able to
        // reach the end node, is a way
        // that comes to my mind now, but
        // I think is not stricly neccesary
        // because once we reach the end node
        // we can break the loop, but we need
        // to know that we reach that node.
        // I think, we can use it as a way
        // to know "visited nodes" when
        // the p < best[node] that means,
        // we already reach that node from other
        // path so is not possible to improve
        // actually, I think is not neccesary
        // we only need a simple set of
        // visited nodes, because at the
        // time we reach the end node
        // we can return the prob.
        unordered_set<int> visited;

        while (!maxHeap.empty()) {
            auto [prob, node] = maxHeap.top();
            maxHeap.pop();

            if (visited.contains(node)) continue;
            visited.insert(node);

            if (node == end_node) return prob;

            for (auto& [next, p] : adj[node]) {
                if (!visited.contains(next)) {
                    maxHeap.push({prob * p, next});
                }
            }
        }

        return 0.0;
    }
};