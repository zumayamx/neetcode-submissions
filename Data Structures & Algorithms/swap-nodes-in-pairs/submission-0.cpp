/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
   public:
    ListNode* swapPairs(ListNode* head) {
        ListNode* dummy = new ListNode(0, head);

        ListNode* first = head;
        ListNode* prev = dummy;
        while (first && first->next) {
            ListNode* nextPair = first->next->next;
            ListNode* second = first->next;

            second->next = first;
            first->next = nextPair;
            prev->next = second;

            prev = first;
            first = nextPair;
        }

        return dummy->next;
    }
};
