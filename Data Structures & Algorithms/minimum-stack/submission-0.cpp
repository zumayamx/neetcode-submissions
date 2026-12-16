class MinStack {
    stack<int> stk1;
    stack<int> stk2;

   public:
    MinStack() = default;

    void push(int val) {
        stk1.push(val);
        if (!stk2.empty()) val = min(val, stk2.top());
        stk2.push(val);
    }

    void pop() {
        stk1.pop();
        stk2.pop();
    }

    int top() { return stk1.top(); }

    int getMin() { return stk2.top(); }
};
