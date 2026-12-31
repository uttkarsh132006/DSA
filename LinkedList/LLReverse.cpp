#include<iostream>
#include<vector>
using namespace std;

/*
Intuition:
To reverse the list, make every node point to the node that came before it.
Keep three pointers: `prev` (the reversed part), `curr` (the node being
processed), and `nextNode` (save the rest of the list before changing links).
After redirecting `curr->next` to `prev`, move all three pointers forward.
When `curr` becomes null, `prev` is the new head.

Time: O(n)   Space: O(1)
*/

  struct ListNode {
      int val;
      ListNode *next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode *next) : val(x), next(next) {}
  };
 
class Solution {
public:
    // Brute force: collect values, then write them back in reverse order.
    // Time: O(n)   Space: O(n)
    ListNode* reverseListBrute(ListNode* head) {
        vector<int> values;
        for (ListNode* curr = head; curr != nullptr; curr = curr->next) {
            values.push_back(curr->val);
        }

        ListNode* curr = head;
        for (int i = static_cast<int>(values.size()) - 1; i >= 0; --i) {
            curr->val = values[i];
            curr = curr->next;
        }

        return head;
    }

    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;

        while (curr != nullptr) {
            ListNode* nextNode = curr->next; // save the remaining list
            curr->next = prev;               // reverse this link
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }
};
