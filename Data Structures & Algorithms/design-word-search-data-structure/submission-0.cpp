class TrieNode {
   public:
    unordered_map<char, TrieNode*> children;
    bool word = false;
};

class WordDictionary {
   private:
    TrieNode* root;

   public:
    WordDictionary() { root = new TrieNode(); }

    void addWord(string word) {
        TrieNode* curr = root;
        for (char& ch : word) {
            if (!curr->children.contains(ch)) {
                curr->children[ch] = new TrieNode();
            }
            curr = curr->children[ch];
        }
        curr->word = true;
    }

    bool dfs(string& word, int i, TrieNode* node) {
        TrieNode* curr = node;
        for (int ch = i; ch < (int)word.size(); ch++) {
            if (word[ch] == '.') {
                for (auto& [_ch, child] : curr->children) {
                    if (dfs(word, ch + 1, child)) return true;
                }
                return false;
            } else {
                if (!curr->children.contains(word[ch])) return false;
                curr = curr->children[word[ch]];
            }
        }
        cout << "word: " << curr->word << endl;
        return curr->word;
    }

    bool search(string word) { return dfs(word, 0, root); }
};
