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
- Get the length of the linked list.

- Add a centinel node at the beginning of the list, to
handle edge case, such as removing the first node of the list.

- Subtract len - n to get how many steps to move from the head to 
the node right before the target, stopping there is what we want, 
because deleting a node means pointing prev->next to target->next.

- Remove the target node and return the dummy->next as head.
 
*/

class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* it = head;

        int length = 0;
        while (it)
        {
            length++;
            it = it->next;
        }

        ListNode* dummy = new ListNode(0, head);
        ListNode* curr = dummy;
        
        int steps = length - n;
        while (steps > 0)
        {
            curr = curr->next;
            steps--;
        }
        curr->next = curr->next->next;

        return dummy->next;

    }
};
