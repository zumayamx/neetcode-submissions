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
    int pairSum(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        // Fast always going to terminate in nullptr
        // because the length of the list is even
        // and fast starts in the first node,
        // it advances two at time.
        // When fast reaches the end (nullptr)
        // slow is at the middle of the list,
        // actually one node to the right of
        // the center of the list
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // We reverse the right part of
        // the linked list
        ListNode* prev = nullptr;
        ListNode* middle = slow;
        ListNode* tail = nullptr;
        while (middle != fast) {
            ListNode* next = middle->next;
            middle->next = prev;
            if (!next) tail = middle;
            prev = middle;
            middle = next;
        }

        int maxTwinSum = 0;
        ListNode* left = head;
        ListNode* right = tail;
        while (left != slow) {
            maxTwinSum = max(left->val + right->val, maxTwinSum);
            left = left->next;
            right = right->next;
        }

        return maxTwinSum;
    }
};