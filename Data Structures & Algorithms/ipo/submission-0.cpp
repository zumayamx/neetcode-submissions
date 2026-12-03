/* Input: k = 3, w = 0, profits = [1,4,2,3], capital = [0,3,1,1]


[0, 1, 1, 3]

[1, 2, 3, 4]

1, 4, 8.

I think one approach could be a max heap, because
since take a project does not change our capital,
that means, it's not a cost that we need to
substract from our current capital, we only want
to get the maximun profit every time, the maximum
profit that we can take with our current capital.

[0, 1, 1, 3]

[1, 2, 3, 4]

1, 4, 8.

So back with the same example, we sort our capital array
but we need to maintain that corresponding property
from our capital array to our profits array.

The first idea that comes to my mind is to have construct
our own sort function, to hanlde that corresponding property
instead of use the sort function in the STD.

I wanto to mention, that we need to sort our capital array
first, because in that way we will push all projects that
we can take with our capital, without losing any, because
the input array is not sorted, so to take all possible projects
with our capital we would need to traverse all the array, but
if we sorted by capital, we take (push) projects as our capital
grows, and by take projects, I refer to take profits.

- As our capital grows, we need to push the projects that we are "unlocking"
- Since, our max heap gurantee to always have the maximun value on the top,
- if we increment our capital, and push new projects that don't necessarily
- have greater profits than our past projects, our main heap always mantain
- that max profit project that we can take with out current capital.

Pseudocode:
To not lose the corresponding property, we could create a data type pair
that saves the capital and the profit of the project.

Then we sort our array, by capital (that would be the first element in the pair)

We are allow to take up to k projects, so we run a for loop from 0 to k - 1
for each iteration we need to push all possible projects we can take with
our current capital to our max heap, and I think we can only pass the second element
of our pair to our max heap, to do the things more easy and our heap works with
int instead of pairs, becuase in the context of our heap the first element
of the pair doesn't matter. Once we don't have more projects to add, that means
we need to take one of them, we take it from the top of our heap and add it with
our current capital, then we pass to the next iteration and sice we updated our
capital, we neet to push new projects that possibly could have greater profits.

Our algorithm ends once, we have take up to k projects and return our
computed capital.

Output: 8
*/

class MaxHeap {
    vector<int> heap_;

   private:
    void push_(int val) {
        heap_.push_back(val);
        int i = heap_.size() - 1;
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

   public:
    MaxHeap() { heap_.push_back(0); }
    void push(int val) { push_(val); }
    void pop() { pop_(); }
    int top() { return top_(); }
};

class Solution {
   public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        vector<pair<int, int>> capitalProfit;

        for (int i = 0; i < (int)capital.size(); i++) {
            capitalProfit.push_back({capital[i], profits[i]});
        }

        sort(capitalProfit.begin(), capitalProfit.end());

        MaxHeap* maxHeap = new MaxHeap();
        int j = 0;
        for (int i = 0; i < k; i++) {
            while (j < (int)capitalProfit.size() && capitalProfit[j].first <= w) {
                maxHeap->push(capitalProfit[j].second);
                j++;
            }
            cout << "top: " << maxHeap->top() << endl;
            w += maxHeap->top();
            maxHeap->pop();
        }

        return w;
    }
};