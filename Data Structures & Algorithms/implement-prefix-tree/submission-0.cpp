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
