#include<iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    
    Node(int value) {
        data = value;
        next = nullptr;
    }
};


//inserting a head
Node* insertHead(Node* head,int val){
     

    Node* temp=new Node(val);

    temp->next=head;
    head=temp;
    return head;
}


//insert a tail
Node* insetTail(Node* head,int val){
    if(head==NULL)return new Node(val);

    Node* temp=head;
    while(temp->next){
        temp=temp->next;
    }

    temp->next=new Node(val);

    return head;
}

//inserting at a given pos
Node* insetKth(Node* head,int k,int val){
     
    if (k < 1) return head;
    if (head == nullptr) {
        return (k == 1) ? new Node(val) : nullptr;
    }

    if(k==1){
        Node* temp=new Node(val);
        temp->next=head;
        return temp;
    }

    int cnt=0;
    Node* temp=head;
    Node* prev=NULL;

    
    while(temp){
        cnt++;
        if(cnt==k){
            Node* newNOde=new Node(val);
            prev->next=newNOde;
            newNOde->next=temp;
             
            break;
        }
        prev=temp;
        temp=temp->next;
    }

    if (cnt == k - 1) {
        Node* newNode = new Node(val);
        prev->next = newNode;
    }
    return head;

    



}