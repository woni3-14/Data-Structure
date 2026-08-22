//연결리스트로 큐 구현

#include <stdio.h>
#include <stdlib.h>

typedef char element;
typedef struct QueueNode{
    element data;
    struct QueueNode* link;
} QueueNode;

typedef struct{
    QueueNode *front,*rear;
} LinkedQueueType;

void init(LinkedQueueType* q){
    q->front=NULL;
    q->rear=NULL;
}

int is_empty(LinkedQueueType *q){
    if(q->front==NULL) return 1;
    else return 0;
}

void enqueue(LinkedQueueType *q,element item){
    QueueNode* temp=(QueueNode*)malloc(sizeof(QueueNode));
    temp->data=item;
    temp->link=NULL;
    if(is_empty(q)){
        q->front=temp;
        q->rear=temp;
    }
    else{
        q->rear->link=temp;
        q->rear=temp;
    }
}

element dequeue(LinkedQueueType *q){
    QueueNode *temp=q->front;
    element data;
    if(is_empty(q)){
        fprintf(stderr,"스택 공백\n");
        exit(1);
    }
    else{
        data=temp->data;
        q->front=q->front->link;
        if(q->front==NULL)
            q->rear=NULL;
        free(temp);
        return data;
    }
}

void print_queue(LinkedQueueType *q){
    for(QueueNode* p=q->front;p!=NULL;p=p->link){
        printf("%c | ",p->data);
    }
    printf("NULL\n");
}

int main(){
    LinkedQueueType q;
    init(&q);

    enqueue(&q,'a'); print_queue(&q);
    enqueue(&q,'b'); print_queue(&q);
    enqueue(&q,'c'); print_queue(&q);
    dequeue(&q); print_queue(&q);
    enqueue(&q,'d'); print_queue(&q);

    return 0;
}