// ITERATIVE APPROACH
class Solution {
   public:
    vector<int> postorderTraversal(TreeNode* root) {
        if (!root) return {};

        stack<pair<TreeNode*, bool>> stk;
        stk.push({root, false});

        vector<int> res;
        while (!stk.empty()) {
            pair<TreeNode*, bool> curr = stk.top();
            stk.pop();

            if (curr.first) {
                if (curr.second) {
                    res.push_back(curr.first->val);
                } else {
                    curr.second = true;
                    stk.push(curr);
                    stk.push({curr.first->right, false});
                    stk.push({curr.first->left, false});
                }
            }
        }

        return res;
    }
};