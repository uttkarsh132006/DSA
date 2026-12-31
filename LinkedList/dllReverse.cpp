#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* prev;
    ListNode* next;
    ListNode() : val(0), prev(nullptr), next(nullptr) {}
    ListNode(int x) : val(x), prev(nullptr), next(nullptr) {}
};

class Solution {
public:
    // Brute force: store node pointers, then reconnect them in reverse order.
    // Time: O(n)   Space: O(n)
    ListNode* reverseListBrute(ListNode* head) {
        vector<ListNode*> nodes;
        for (ListNode* curr = head; curr != nullptr; curr = curr->next) {
            nodes.push_back(curr);
        }

        int n = static_cast<int>(nodes.size());
        for (int i = n - 1; i >= 0; --i) {
            nodes[i]->prev = (i + 1 < n) ? nodes[i + 1] : nullptr;
            nodes[i]->next = (i > 0) ? nodes[i - 1] : nullptr;
        }

        return nodes.empty() ? nullptr : nodes.back();
    }

    // Optimal: swap next and prev for every node.
    // Time: O(n)   Space: O(1)
    ListNode* reverseList(ListNode* head) {
        ListNode* curr = head;
        ListNode* newHead = nullptr;

        while (curr != nullptr) {
            swap(curr->next, curr->prev);
            newHead = curr;// we caould also write at the end curr->next to go back and return the new head 
            curr = curr->prev; // after swapping, this is the old next node
        }

        return newHead;
    }
};
