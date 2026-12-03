/*
MAX AND MIN HEAP APPROACH,
REMEMBER:
PUSH PERCOLATE UP
POP PERCOLATE DOWN
*/

class MaxHeap {
    vector<int> heap_;

   private:
    void push_(int val) {
        heap_.push_back(val);
        int i = (int)heap_.size() - 1;
        while (i / 2 > 0 && heap_[i] > heap_[i / 2]) {
            int tmp = heap_[i];
            heap_[i] = heap_[i / 2];
            heap_[i / 2] = tmp;
            i = i / 2;
        }
    }

    void pop_() {
        if ((int)heap_.size() == 1) return;
        if ((int)heap_.size() == 2) {
            heap_.pop_back();
            return;
        }

        heap_[1] = heap_.back();
        heap_.pop_back();

        int i = 1;
        while (i * 2 < (int)heap_.size()) {
            if (i * 2 + 1 < (int)heap_.size() && heap_[i * 2 + 1] > heap_[i * 2] &&
                heap_[i * 2 + 1] > heap_[i]) {
                int tmp = heap_[i];
                heap_[i] = heap_[i * 2 + 1];
                heap_[i * 2 + 1] = tmp;
                i = i * 2 + 1;
            } else if (heap_[i * 2] > heap_[i]) {
                int tmp = heap_[i];
                heap_[i] = heap_[i * 2];
                heap_[i * 2] = tmp;
                i = i * 2;
            } else
                break;
        }
    }

    int top_() {
        if ((int)heap_.size() == 1) return 0;
        return heap_[1];
    }

    int size_() {
        if ((int)heap_.size() == 1) return 0;
        return (int)heap_.size() - 1;
    }

   public:
    MaxHeap() { heap_.push_back(0); }
    void push(int val) { push_(val); }
    void pop() { pop_(); }
    int top() { return top_(); }
    int size() { return size_(); }
};
class MinHeap {
    vector<int> heap_;

   private:
    void push_(int val) {
        heap_.push_back(val);
        int i = (int)heap_.size() - 1;
        while (i / 2 > 0 && heap_[i] < heap_[i / 2]) {
            int tmp = heap_[i];
            heap_[i] = heap_[i / 2];
            heap_[i / 2] = tmp;
            i = i / 2;
        }
    }

    void pop_() {
        if ((int)heap_.size() == 1) return;
        if ((int)heap_.size() == 2) {
            heap_.pop_back();
            return;
        }

        heap_[1] = heap_.back();
        heap_.pop_back();

        int i = 1;
        while (i * 2 < (int)heap_.size()) {
            if (i * 2 + 1 < (int)heap_.size() && heap_[i * 2 + 1] < heap_[i * 2] &&
                heap_[i * 2 + 1] < heap_[i]) {
                int tmp = heap_[i];
                heap_[i] = heap_[i * 2 + 1];
                heap_[i * 2 + 1] = tmp;
                i = i * 2 + 1;
            } else if (heap_[i * 2] < heap_[i]) {
                int tmp = heap_[i];
                heap_[i] = heap_[i * 2];
                heap_[i * 2] = tmp;
                i = i * 2;
            } else
                break;
        }
    }

    int top_() {
        if ((int)heap_.size() == 1) return 0;
        return heap_[1];
    }

    int size_() {
        if ((int)heap_.size() == 1) return 0;
        return heap_.size() - 1;
    }

   public:
    MinHeap() { heap_.push_back(0); }

    void push(int val) { push_(val); }
    void pop() { pop_(); }
    int top() { return top_(); }
    int size() { return size_(); }
};

class MedianFinder {
    MaxHeap* maxHeap;
    MinHeap* minHeap;

   public:
    MedianFinder() {
        maxHeap = new MaxHeap();
        minHeap = new MinHeap();
    }

    void addNum(int num) {
        maxHeap->push(num);
        if (maxHeap->top() > minHeap->top()) {
            minHeap->push(maxHeap->top());
            maxHeap->pop();
        }

        if (maxHeap->size() > minHeap->size() + 1) {
            minHeap->push(maxHeap->top());
            maxHeap->pop();
        }

        if (minHeap->size() > maxHeap->size() + 1) {
            maxHeap->push(minHeap->top());
            minHeap->pop();
        }
    }

    double findMedian() {
        if (maxHeap->size() > minHeap->size()) {
            return static_cast<double>(maxHeap->top());
        } else if (minHeap->size() > maxHeap->size()) {
            return static_cast<double>(minHeap->top());
        } else {
            return (static_cast<double>(maxHeap->top()) + minHeap->top()) / 2;
        }
    }
};
