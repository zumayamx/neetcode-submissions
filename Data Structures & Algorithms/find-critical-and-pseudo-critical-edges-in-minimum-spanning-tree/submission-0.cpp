// KRUSKAL APPROACH
// BY DEFINITION:
// - CRITICAL EDGE: AN EDGE THAT REMOVING IT
// FROM THE GRAPH, INCREASES THE WEIGHT
// OF THE MST (ALL MST's) REMEMBER,
// THERE ARE MULTIPLE VALID MST IN A GRAPH
// SO IF YOU REMOVE AN EDGE FROM THE
// GRAPH AND THAT CAUSES THE WEIGH
// OF THE ORIGINAL MST (WITH THAT EDGE)
// IS INCREASED, THAT MEANS ALL PREVIUS
// MST DOES NOT EXISTS ANYMORE, THEREFORE
// THAT EDGE APPEARS IN ALL PREVIOUS
// VALID MST's
//
// - PSEUDOCRITICAL EDGE: AN EDGE THAT
// FORCING IT TO THE MST, KEEPS THE
// ORIGINAL WEIGHT, THAT MEANS IT
// APPEARS IT AT LEAST ONE VALID MST
// BUT IF THE WEIGHT IS GREATER
// THAT MEANS AMONG ALL VALID MSTS
// IT DOESN'T APPEAR IN ANY OF THEM
// BECAUSE THE WEIGHT IS GREATER THAN
// ALL VALID MST's

class UnionFind {
   private:
    unordered_map<int, int> parent;
    unordered_map<int, int> rank;
    unordered_map<int, int> size;

   public:
    UnionFind(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
            size[i] = 1;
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
            size[p1] = size[p1] + size[p2];
        } else if (rank[p1] < rank[p2]) {
            parent[p1] = p2;
            size[p2] = size[p2] + size[p1];
        } else {
            parent[p1] = p2;
            rank[p2]++;
            size[p2] = size[p2] + size[p1];
        }

        return true;
    }

    int getMaxSize() {
        int maxSize = 0;
        for (auto& [node, s] : size) {
            if (parent[node] == node) maxSize = max(maxSize, s);
        }
        return maxSize;
    }
};

class Solution {
   public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int m = (int)edges.size();
        vector<vector<int>> edgesCopy = edges;

        for (int i = 0; i < m; i++) {
            edges[i].push_back(i);
        }

        sort(edges.begin(), edges.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[2] < b[2]; });

        // IM NOT SURE IF IT INITIALIZES WITH N OR N + 1
        // IN MY MIND IS N + 1, BECAUSE N IS THE VERTICES
        // SO N + 1 WOULD BE THE REAL NODES (ELEMENTS)
        // IN THE UF
        UnionFind uf(n);

        int originalMstWeight = 0;
        for (int i = 0; i < m; i++) {
            if (uf.unionSets(edges[i][0], edges[i][1])) {
                originalMstWeight += edges[i][2];
            }
        }

        // THEN HERE WE FIND THE CRITICAL AND PSEUDOCRITICAL
        // EDGES
        vector<int> criticalEdges;
        vector<int> pseudoCriticalEdges;
        for (int i = 0; i < m; i++) {
            int currentMstWeight = 0;
            uf = UnionFind(n);
            for (int j = 0; j < m; j++) {
                if (i != j && uf.unionSets(edges[j][0], edges[j][1])) {
                    currentMstWeight += edges[j][2];
                }
            }

            // THIS IS A CRITICAL EDGE, WE CONTINUE
            // BECAUSE WE DON'T WANT TO CHECK
            // IF THIS IS A PSEUDOCRITICAL, BECAUSE
            // BY THE DEFINITION OF THE PROBLEM IT
            // COULDN'T BE, WE CHECK IF THE COMPUTED
            // MST WITHOUT THAT EDGE IS GREATER OR
            // IF IT WAS NOT POSSIBLE TO BUILD AN MST
            if (uf.getMaxSize() != n || currentMstWeight > originalMstWeight) {
                criticalEdges.push_back(edges[i][3]);
                continue;
            }

            // THEN CHECK IF IT IS A PSEUDOCRITICAL
            // EDGE, FORCING IT TO THE MST
            uf = UnionFind(n);
            uf.unionSets(edges[i][0], edges[i][1]);
            int forcedMstWeight = edges[i][2];

            for (int j = 0; j < m; j++) {
                if (uf.unionSets(edges[j][0], edges[j][1])) {
                    forcedMstWeight += edges[j][2];
                }
            }

            // IF THE FORCED MST WEIGH IS NOT GREATER
            // THAN THE ORIGINAL MST WEIGHT, THAT MEANS
            // THIS EDGE APPEARS AT LEAST IN ONE VALID
            // MST, WE LEVERAGE THE UF PROPERTY THAT
            // DON'T CREATES CYCLES, THEREFORE WHEN THE FOR
            // LOOP ENDS, WE ARE SURE WE HAVE A VALID MST,
            // ACTUALLY I THINK WE CAN APPLY A OPTIMIZATION
            // IN THE FOR LOOPS THAT CREATES AN MST, WE CAN
            // STOP IT WHEN WE CONNECT ALL THE NODES AND
            // THAT IS WHEN OUR UF.SIZE() IS EQUALS TO THE
            // NUMBER OF NODES, ACTUALLY OUR SIZE FUNCTION
            // DON'T WORKS HERE, BECAUSE TO KNOW IF WE HAVE
            // GENERATED AN MST VALID, WE NEED TO ITERATE
            // OVER ALL THE SETS IN OUR UF, WHICH I THINK
            // IS NOT EFFICIENT, WELL IN FACT I THINK THERE
            // IS NO BETTER WAY, BUT I NEED TO CONSTRUCT
            // A FUNCTION TO GET THE SUBSET WITH THE MAXIMUM
            // SIZE AMONG ALL SUBSETS
            if (forcedMstWeight == originalMstWeight) {
                pseudoCriticalEdges.push_back(edges[i][3]);
            }
        }

        vector<vector<int>> ans;
        ans.push_back(criticalEdges);
        ans.push_back(pseudoCriticalEdges);

        return ans;
    }
};