#include<iostream>
using namespace std;

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

class Solution {
public:
    // Function to print all node values from head to tail.
    void printLinkedList(Node* head) {
        // Start traversal from the head node.
        Node* current = head;

        // Visit every node until the null end appears.
        while (current != nullptr) {
            // Print the current node value.
            cout << current->data;

            // Print a space only when another node remains.
            if (current->next != nullptr) {
                cout << " ";
            }

            // Move forward to the next node in the chain.
            current = current->next;
        }

        // Move output cursor to the next line after printing finishes.
        cout << "\n";
    }
};

// Function to create a linked list from an array.
Node* createList(vector<int>& values) {
    // Return null for an empty input array.
    if (values.empty()) {
        return nullptr;
    }

    // Create the head node from the first value.
    Node* head = new Node(values[0]);
    Node* tail = head;

    // Append all remaining values one by one.
    for (int index = 1; index < (int)values.size(); index++) {
        tail->next = new Node(values[index]);
        tail = tail->next;
    }

    return head;
}

// Driver code.
int main() {
    vector<int> values = {1, 2, 3, 4, 5};
    Node* head = createList(values);

    Solution sol;
    sol.printLinkedList(head);
    return 0;
}


