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

//delete the head
Node* del1(Node* head){
    if(!head)return head;//if no ll

    Node* temp=head;
    head=head->next;
    free(temp); //delete temp
    return head;
}

//deklete tail
Node* deleteTial(Node* head){
    if(head==NULL||head->next==NULL)return NULL; //ll whit 1 ell or 0

    Node* temp=head;

    while(temp->next->next!=NULL){//stops at the 2nd last ele
        temp=temp->next;
    }

    free(temp->next);

    temp->next=NULL;
    return head;

}

//kth elemt
Node* deleteKth(Node* head,int k){
     

    if(!head)return NULL;

    Node* temp;
    if(k==1){
        temp=head;
        head=head->next;
        free(temp);
        return head;
    }

    temp=head;
    int cnt=0;
    Node* prev=NULL;

    while(temp){
        cnt++;
        if(cnt==k){
            prev->next=temp->next;
            free(temp);
            break;
        }
        prev=temp;
        temp=temp->next;
    }

    return head;

}

