
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef char element[20];
typedef struct DlistNode{
    element data;
    struct DlistNode* llink;
    struct DlistNode* rlink;
} DlistNode;

DlistNode* current;

void dinsert(DlistNode* before,element data){
    DlistNode *newnode=(DlistNode*)malloc(sizeof(DlistNode));
    strcpy(newnode->data,data);
    newnode->llink=before;
    newnode->rlink=before->rlink;
    before->rlink->llink=newnode;
    before->rlink=newnode;
}

void ddelete(DlistNode* head,DlistNode* removed){
    if(removed==head)return ;
    removed->llink->rlink=removed->rlink;
    removed->rlink->llink=removed->llink;
    free(removed);
}

void init(DlistNode* phead){
    phead->llink=phead;
    phead->rlink=phead;
}

void print_dlist(DlistNode* phead){
    DlistNode* p;
    for(p=phead->rlink;p!=phead;p=p->rlink){
        printf("<-| |%s| |->",p->data);
    }
    printf("\n");
}

int main(){
    char ch;
    DlistNode* head=(DlistNode*)malloc(sizeof(DlistNode));
    init(head);

    dinsert(head,"Mamamia");
    dinsert(head,"Dancing Queen");
    dinsert(head,"Fernando");

    current=head->rlink;
    print_dlist(head);

    do{
        printf("\n명령어를 입력하시오(<,>,q): ");
        ch=getchar();
        if(ch=='<'){
            current=current->llink;
            if(current==head) current=current->llink;
        }
        else if(ch=='>'){
            current=current->rlink;
            if(current==head) current=current->rlink;
        }
        print_dlist(head);
        getchar();
    } while(ch!='q');
}