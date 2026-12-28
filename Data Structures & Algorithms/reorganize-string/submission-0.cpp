class MaxHeap {
    vector<pair<int, char>> heap;  // freq, char

    void percolateUp(int i) {
        while (i / 2 > 0 && heap[i] > heap[i / 2]) {
            swap(heap[i], heap[i / 2]);
            i = i / 2;
        }
    }

    void percolateDown(int i) {
        while (i * 2 <= size_()) {
            if (i * 2 + 1 <= size_() && heap[i * 2 + 1] > heap[i * 2] &&
                heap[i * 2 + 1] > heap[i]) {
                swap(heap[i * 2 + 1], heap[i]);
                i = i * 2 + 1;
            } else if (heap[i * 2] > heap[i]) {
                swap(heap[i * 2], heap[i]);
                i = i * 2;
            } else {
                break;
            }
        }
    }

    void push_(pair<int, char> p) {
        heap.push_back(p);
        percolateUp(static_cast<int>(heap.size()) - 1);
    }

    void pop_() {
        if (size_() == 0) return;
        if (size_() == 1) {
            heap.pop_back();
            return;
        }

        heap[1] = heap.back();
        heap.pop_back();

        percolateDown(1);
    }

    void heapify_(vector<pair<int, char>>& values) {
        heap.clear();
        heap.push_back({0, '\0'});
        heap.insert(heap.end(), values.begin(), values.end());

        for (int parent = size_() / 2; parent > 0; parent--) {
            percolateDown(parent);
        }
    }

    pair<int, char> top_() {
        if (size_() == 0) return {0, '\0'};
        return heap[1];
    }
    int size_() const { return heap.size() <= 1 ? 0 : static_cast<int>(heap.size()) - 1; }

   public:
    MaxHeap() { heap.push_back({0, '\0'}); }
    void push(pair<int, char> p) { push_(p); }
    void pop() { pop_(); }
    void heapify(vector<pair<int, char>>& values) { heapify_(values); }
    pair<int, char> top() { return top_(); }
    int size() const { return size_(); }
    bool empty() const { return size() == 0; }
};

class Solution {
   public:
    void pushChar(string& res, char& last, MaxHeap& maxHeap, pair<int, char>& next) {
        res.push_back(next.second);
        maxHeap.pop();
        if (next.first - 1 > 0) {
            maxHeap.push({next.first - 1, next.second});
        }
        last = next.second;
    }

    string reorganizeString(string s) {
        unordered_map<char, int> freq;
        for (char& c : s) {
            freq[c]++;
        }

        vector<pair<int, char>> values;
        for (const auto& entry : freq) {
            values.push_back({entry.second, entry.first});
        }

        MaxHeap maxHeap;
        maxHeap.heapify(values);

        char last = '\0';
        string res;
        while (!maxHeap.empty()) {
            pair<int, char> next = maxHeap.top();
            if (next.second != last) {
                pushChar(res, last, maxHeap, next);
            } else {
                // put on hold the current max char
                maxHeap.pop();
                if (!maxHeap.empty()) {
                    // get the next max char
                    pair<int, char> next = maxHeap.top();
                    pushChar(res, last, maxHeap, next);
                } else {
                    return "";
                }
                // insert again the prev max
                maxHeap.push({next.first, next.second});
            }
        }
        return res;
    }
};