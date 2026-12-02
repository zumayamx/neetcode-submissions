// SEGMENT TREE APPROACH, HARD

struct Node {
    int l, r;
    bool any = false;
    bool full = false;
    Node* left = nullptr;
    Node* right = nullptr;

    Node(int l, int r) : l(l), r(r) {};
};

class MyCalendar {
    Node* root;

   private:
    void update(Node* node, int qL, int qR) {
        if (qL <= node->l && node->r <= qR) {
            node->full = true;
            node->any = true;
            return;
        }

        int mid = node->l + (node->r - node->l) / 2;

        if (qL <= mid) {
            if (!node->left) {
                node->left = new Node(node->l, mid);
            }
            update(node->left, qL, qR);
        }

        if (qR > mid) {
            if (!node->right) {
                node->right = new Node(mid + 1, node->r);
            }
            update(node->right, qL, qR);
        }

        node->any = true;
    }

    bool query(Node* node, int qL, int qR) {
        if (!node) return false;

        if (node->r < qL || node->l > qR) return false;

        if (node->full) return true;

        if (qL <= node->l && node->r <= qR) return node->any;

        return query(node->left, qL, qR) || query(node->right, qL, qR);
    }

   public:
    MyCalendar() { root = new Node(0, 1e9 - 1); }

    bool book(int startTime, int endTime) {
        int qL = startTime;
        int qR = endTime - 1;

        if (query(root, qL, qR)) return false;

        update(root, qL, qR);
        return true;
    }
};

/**
 * Your MyCalendar object will be instantiated and called as such:
 * MyCalendar* obj = new MyCalendar();
 * bool param_1 = obj->book(startTime,endTime);
 */