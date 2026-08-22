// 원형 리스트 기본
#include <stdio.h>
#include <stdlib.h>

typedef int element;
typedef struct ListNode{
    element data;
    struct ListNode *link;
} ListNode;

ListNode* insert_first(ListNode* head,element data){
    ListNode *node=(ListNode*)malloc(sizeof(ListNode));
    node->data=data;
    if(head==NULL){
        head=node;
        node->link=head;
    }
    else{
        node->link=head->link;
        head->link=node;
    }
    return head;
}

ListNode* insert_last(ListNode* head,element data){
    ListNode* node=(ListNode*)malloc(sizeof(ListNode));
    node->data=data;
    if(head==NULL){
        head=node;
        node->link=head;
    }
    else{
        node->link=head->link;
        head->link=node;
        head=node;
    }
    return head;
}


void print_list(ListNode* head){
    ListNode* p;

    if(head==NULL) return ;
    p=head->link;
    do{
        printf("%d->",p->data);
        p=p->link;
    } while(p!=head->link);
    printf("\n");
}
/*
void print_list(ListNode *head){
    if(head==NULL) return;
    for(ListNode* p=head->link;(p->link)!=head->link;p=p->link)
        printf("%d->",p->data);
    printf("\n");
}*/
// for문 이용하려면 사실상 while문이랑 똑같이 써야함.. 의미없음
// 이 코드는 마지막 노드 출력 안 됨. 
// do-while문을 수용하고 빈 리스트, 큐 등의 자료구조에서 쓰레기값 출력하는 건 if문으로 따로 막는 게 나을 듯.

int main(){
    ListNode *head=NULL;

    head=insert_last(head,20);
    head=insert_last(head,30);
    head=insert_last(head,40);
    head=insert_first(head,10);

    print_list(head);
    return 0;
}
