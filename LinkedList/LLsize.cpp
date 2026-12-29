#include<iostream>
using namespace std;

template <typename T>
class ListNode{
public:
    T data;
    ListNode<T>* next;

    ListNode(T x){
        data=x;
        next=nullptr;
    }

    ListNode(T x,T* y){
        this->data=x;
        this->node=y;
    }
};


class Solution {
public:
    int getLength(ListNode<int>* head) {
         ListNode<int>* temp=head;
         int cnt=0;
         while(temp){
            cnt++;
            temp=temp->next;//next has the address of the next node not the value so when we do this its pointing to th
            //e next value
         
        }

         return cnt;
    }
};


//searching the value
class Solution1 {
public:
    bool searchKey(ListNode<int>* head, int key) {
        // Your code goes here
        ListNode<int>* temp=head;
        while(temp){
            if(temp->data==key)return true;

            temp=temp->next;
        }
        return false;
    }
};