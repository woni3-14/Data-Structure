// 레벨 순회

#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#define MAX 100

typedef struct TreeNode{
    int data;
    struct TreeNode *left,*right;
} TreeNode;

typedef TreeNode* element;
typedef struct {
    int front,rear;
    element data[MAX];
} QueType;

void error(char* message){
    fprintf(stderr,"%s\n",message);
    exit(1);
}

void init(QueType *q){
    q->front=0;
    q->rear=0;
}

int is_empty(QueType *q){
    return (q->front==q->rear);
}

int is_full(QueType *q){
    return q->front==(q->rear+1)%MAX;
}

void enqueue(QueType *q,element item){
    if(is_full(q)) error("큐 포화\n");
    else{
        q->rear=(q->rear+1)%MAX;
        q->data[q->rear]=item;
    }
}

element dequeue(QueType *q){
    if(is_empty(q)) error("큐 공백\n");
    else{
        q->front=(q->front+1)%MAX;
        return q->data[q->front];
    }
}

// 레벨 순회
void level_order(TreeNode *ptr){
    QueType q;
    init(&q);

    if(ptr==NULL) return;
    enqueue(&q,ptr);
    while(!is_empty(&q)){
        ptr=dequeue(&q);
        printf("[%d]",ptr->data);
        if(ptr->left)
            enqueue(&q,ptr->left);
        if(ptr->right)
            enqueue(&q,ptr->right);
    }
}

TreeNode n1 = { 1,  NULL, NULL };
TreeNode n2 = { 4,  &n1,  NULL };
TreeNode n3 = { 16, NULL, NULL };
TreeNode n4 = { 25, NULL, NULL };
TreeNode n5 = { 20, &n3,  &n4 };
TreeNode n6 = { 15, &n2,  &n5 };
TreeNode *root = &n6;

int main(){
    printf("레벨 순회=");
    level_order(root);
    printf("\n");
    return 0;
}