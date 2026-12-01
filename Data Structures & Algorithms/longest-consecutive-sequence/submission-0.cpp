class UnionFind {
   private:
    vector<int> parent;
    vector<int> rank;
    vector<int> size;

   public:
    UnionFind(int n) {
        parent.assign(n, 0);
        rank.assign(n, 0);
        size.assign(n, 0);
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
        } else if (rank[p2] > rank[p1]) {
            parent[p1] = p2;
            size[p2] = size[p2] + size[p1];
        } else {
            parent[p1] = p2;
            rank[p1]++;
            size[p2] = size[p2] + size[p1];
        }

        return true;
    }

    // recieves an element of
    // the group and return
    // its size, actually this funcion
    // could extrictly recive a parent
    // but in this case we get
    // the parent inside.
    int getSize(int a) {
        int p = find(a);
        return size[p];
    }

};

class Solution {
   public:
    int longestConsecutive(vector<int>& nums) {
        int n = (int)nums.size();

        // This hash map avoids to add
        // duplicate elements (nodes)
        // to our union find, because
        // each key is unique, so
        // each key belongs to only 1
        // node
        unordered_map<int, int> valueIndex;
        for (int i = 0; i < n; i++) {
            valueIndex[nums[i]] = i;
        }

        UnionFind* uf = new UnionFind(n);

        for (int& v : nums) {
            if (valueIndex.contains(v + 1)) {
                uf->unionSets(valueIndex[v], valueIndex[v + 1]);
            }
        }

        int maxSize = 0;
        for (auto& [_v, idx] : valueIndex) {
            maxSize = max(maxSize, uf->getSize(idx));
        }
        return maxSize;
    }
};
