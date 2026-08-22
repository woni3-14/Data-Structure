// 선형 큐 기본
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef int element;
typedef struct {
    element data[MAX];
    int front;
    int rear;
} QueueType;

void error(char *message){
    fprintf(stderr,"%s\n",message);
    exit(1);
}

void init_que(QueueType *q){
    q->front=-1;
    q->rear=-1;
}

void que_print(QueueType *q){
    for(int i=0;i<MAX;i++){
        if(i<=q->front||i>q->rear) printf("  | ");
        else printf("%d | ",q->data[i]);
    }
    printf("\n");
}

int is_full(QueueType* q){
    if(q->rear==MAX-1) return 1;
    else return 0;
}

int is_empty(QueueType *q){
    if(q->front==q->rear) return 1;
    else return 0;
}

void enqueue(QueueType *q,int item){
    if(is_full(q)){
        error("큐 포화\n");
        exit(1);
    }
    q->data[++(q->rear)]=item;
}

int dequeue(QueueType* q){
    if(is_empty(q)){
        error("큐 공백\n");
        exit(1);
    }
    return (q->data[++(q->front)]);
}

int main(){
    int item=0;
    QueueType q;
    init_que(&q);

    enqueue(&q,10); que_print(&q);
    enqueue(&q,20); que_print(&q);
    enqueue(&q,20); que_print(&q);

    item=dequeue(&q); que_print(&q);
    item=dequeue(&q); que_print(&q);
    item=dequeue(&q); que_print(&q);

    return 0;
}