class Solution {
   public:
    int evalRPN(vector<string>& tokens) {
        stack<int> stk;
        int a;
        int b;
        for (string& c : tokens) {
            if (c == "+") {
                a = stk.top();
                stk.pop();
                b = stk.top();
                stk.pop();
                stk.push(a + b);
                continue;
            } else if (c == "-") {
                a = stk.top();
                stk.pop();
                b = stk.top();
                stk.pop();
                stk.push(b - a);
                continue;
            } else if (c == "*") {
                a = stk.top();
                stk.pop();
                b = stk.top();
                stk.pop();
                stk.push(a * b);
                continue;
            } else if (c == "/") {
                a = stk.top();
                stk.pop();
                b = stk.top();
                stk.pop();
                stk.push(b / a);
                continue;
            } else {
                stk.push(stoi(c));
            }
        }

        return stk.top();
    }
};
