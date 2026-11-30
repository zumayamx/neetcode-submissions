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
    bool dfs(vector<vector<char>>& board, PrefixTree* pTree, vector<vector<bool>>& visited,
             string& currWord, int r, int c, int& ROWS, int& COLS) {
        currWord += board[r][c];
        visited[r][c] = true;

        if (!pTree->startsWith(currWord)) {
            currWord.pop_back();
            visited[r][c] = false;
            return false;
        }

        if (pTree->search(currWord)) return true;

        vector<pair<int, int>> dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (auto& [dr, dc] : dirs) {
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !visited[nr][nc]) {
               if(dfs(board, pTree, visited, currWord, nr, nc, ROWS, COLS)) return true;
            }
        }

        currWord.pop_back();
        visited[r][c] = false;
        return false;
    }

    bool exist(vector<vector<char>>& board, string word) {
        PrefixTree* pTree = new PrefixTree();
        pTree->insert(word);

        int ROWS = (int)board.size();
        int COLS = (int)board[0].size();

        vector<vector<bool>> visited(ROWS, vector<bool>(COLS));
        string currWord;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (dfs(board, pTree, visited, currWord, r, c, ROWS, COLS)) return true;
            }
        }
        return false;
    }
};
