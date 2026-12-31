#include<iostream>
using namespace std;

class Node{
public:
    int data;
    Node* next;
    Node* prev;

    Node(int data,Node* next=nullptr,Node* prev=nullptr){
        this->data=data;
        this->next=next;
        this->prev=prev;
    }
     
};

//arr to dll
Node* arrTodll(int arr[],int n){
    if(n==0)return nullptr;

    Node* head=new Node(arr[0]);

    
    Node* temp=head;
    Node* back=temp;
     

    for(int i=1;i<n;i++){
        Node* newNode=new Node(arr[i]);
        newNode->prev=back;
        back->next=newNode;
        back=newNode;
    }

    return head;


}


