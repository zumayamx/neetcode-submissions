class TreeNode {
   public:
    unordered_map<char, TreeNode*> children;
    bool word = false;
};

class PrefixTree {
   private:
    TreeNode* root;

   public:
    PrefixTree() { root = new TreeNode(); }

    void insert(string word) {
        TreeNode* curr = root;
        for (char& ch : word) {
            if (!curr->children.contains(ch)) {
                curr->children[ch] = new TreeNode();
            }
            curr = curr->children[ch];
        }
        curr->word = true;
    }

    bool search(string word) {
        TreeNode* curr = root;
        for (char& ch : word) {
            if (!curr->children.contains(ch)) return false;
            curr = curr->children[ch];
        }
        return curr->word;
    }

    bool startsWith(string prefix) {
        TreeNode* curr = root;
        for (char& ch : prefix) {
            if (!curr->children.contains(ch)) return false;
            curr = curr->children[ch];
        }
        return true;
    }
};

class Solution {
   public:
    void dfs(vector<vector<char>>& board, PrefixTree* pTree, string& currWord,
             vector<vector<bool>>& visited, unordered_set<string>& wFound, int r, int c, int& ROWS,
             int& COLS) {
        // cout << "dfs call - " << "row: " << r << " col: " << c << endl;
        currWord += board[r][c];
        visited[r][c] = true;

        if (!pTree->startsWith(currWord)) {
            currWord.pop_back();
            visited[r][c] = false;
            return;
        }

        if (pTree->search(currWord)) {
            if (!wFound.contains(currWord)) {
                // cout << "word found: " << currWord << endl;
                wFound.insert(currWord);
            }
        }

        vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (auto& [dr, dc] : dirs) {
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !visited[nr][nc]) {
                dfs(board, pTree, currWord, visited, wFound, nr, nc, ROWS, COLS);
                // cout << "currWord: " << currWord << endl;
            }
        }
        currWord.pop_back();
        visited[r][c] = false;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        PrefixTree* pTree = new PrefixTree();
        for (string& w : words) {
            pTree->insert(w);
        }

        int ROWS = (int)board.size();
        int COLS = (int)board[0].size();
        unordered_set<string> wFound;
        string currWord;
        vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                dfs(board, pTree, currWord, visited, wFound, r, c, ROWS, COLS);
            }
        }

        vector<string> res;
        for (const string& w : wFound) {
            res.push_back(w);
        }

        return res;
    }
};
