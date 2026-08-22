#include <stdio.h>
#include <stdlib.h>

typedef int element;
typedef struct ListNode
{
    element data;
    struct ListNode *link;
} ListNode;

ListNode* insert_first(ListNode *head,int value){
    ListNode *p=(ListNode*)malloc(sizeof(ListNode));
    p->data=value;
    p->link=head;
    head=p;

    return head;
}

ListNode* insert(ListNode* head,ListNode* pre,element value){
    ListNode *p=(ListNode*)malloc(sizeof(ListNode));
    p->data=value;
    p->link=pre->link;
    pre->link=p;

    return head;
}

ListNode* delete_first(ListNode* head){
    ListNode* removed;
    if(head==NULL)return NULL;
    removed=head;
    head=removed->link;
    free(removed);

    return head;
}

/*void delete(ListNode* head,ListNode* pre){
    ListNode *removed;
    removed=pre->link;
    pre->link=removed->link;
    free(removed);

    return ;
}*/

void print_list(ListNode* head){
    for(ListNode* p=head;p!=NULL;p=p->link)
        printf("%d->",p->data);
    printf("NULL \n");
}

ListNode* delete(ListNode* head,ListNode* pre){

    ListNode *removed;

    removed=pre->link;

    pre->link=removed->link;

    free(removed);



    return head;

} 

/*ListNode* f(ListNode* head){
    for(ListNode* p=head;p!=NULL;p=p->link){
        ListNode* tmp=p;
        for(ListNode* q=p->link;q!=NULL;q=q->link){
            if(p->data==q->data) {
                delete(head,tmp);
                tmp=tmp->link;
            }
            else tmp=tmp->link;
        }
    }
    return head;
}*/

/*void f(ListNode* head){
    ListNode* p=head;
    ListNode *q,*tmp;

    while(p!=NULL&&p->link!=NULL){
        tmp=p;
        q=p->link;
        while(q!=NULL){
            if(p->data==q->data) {
                tmp->link=q->link;
                free(q);
                q=tmp->link;
            }
            else{
                tmp=tmp->link;
                q=q->link;
            }
        }
        p=p->link;
    }
    return ;
}*/ //성공한 코드

/*void f(ListNode* head){
    for(ListNode* p=head;p!=NULL;p=p->link){
        ListNode* tmp=p;
        for(ListNode* q=p->link;q!=NULL;){
            if(p->data==q->data) {
                tmp->link=q->link;
                free(q);
                q=tmp->link;
            }
            else {
                tmp=tmp->link;
                q=q->link;
            }
        }
    }
    return;
}*/ // 성공한 코드
//while이 더 편할 지도..for문으로 쓰니까 if로 증감조건을 나눠야 할 경우를 생각을 못 하네.

void f(ListNode* head){
    for(ListNode* p=head;p!=NULL;p=p->link){
        ListNode* tmp=p;
        for(ListNode* q=p->link;q!=NULL;){
            if(p->data==q->data) {
                delete(head,tmp);
                q=tmp->link;
            }
            else{
                q=q->link;
                tmp=tmp->link;
            }
        }
    }
    return ;
} //성공한 코드

/*ListNode* f(ListNode* head){

    for(ListNode* p=head;p!=NULL;p=p->link){

        ListNode* tmp=p;

        for(ListNode* q=p->link;q!=NULL;){

            if(p->data==q->data) {

                head=delete(head,tmp);
                q=tmp->link;

            }
            else {
                tmp=tmp->link;
                q=q->link;
            }
        }
    }
    return head;
}*/ //성공한 코드, 강의자료에 있는 delete 함수 그대로 활용.

int main(){
    ListNode* head=NULL;

    head=insert_first(head,10);
    head=insert_first(head,40);
    head=insert_first(head,20);
    head=insert_first(head,30);
    head=insert_first(head,20);
    head=insert_first(head,10);
    print_list(head);

    f(head);
    print_list(head);
    
    return 0;
}