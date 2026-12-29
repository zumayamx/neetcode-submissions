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

/*
- Find the middle point
- Reverse from the middle to the end (to have two halves),
  because at the end the order is 0, n-1, 1, n-2... so
  it's the list and its reverse merged with elements
  interleaved
- Build the final list, interleaving the
elements

*/

class Solution {
   public:
    void reorderList(ListNode* head) {
        if (!head || !head->next) return;

        ListNode* slow = head;
        ListNode* fast = head;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* prev = nullptr;
        ListNode* curr = slow;

        while (curr) {
            ListNode* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        ListNode* first = head;
        ListNode* second = prev;

        while (second->next) {
            ListNode* next_f = first->next;
            ListNode* next_s = second->next;

            first->next = second;
            second->next = next_f;

            first = next_f;
            second = next_s;
        }
    }
};
