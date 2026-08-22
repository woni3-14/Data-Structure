//원형 큐 기본
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef int element;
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

void queue_print(QueType *q){
    printf("Queue(fornt=%d,rear=%d)= ",q->front,q->rear);
    if(!is_empty(q)){
        int i=q->front;
        do{
            i=(i+1)%MAX;
            printf("%d | ",q->data[i]);
            if(i==q->rear) break;
        } while(i!=q->front);
    }
    printf("\n");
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

int main(){
    QueType q;
    int element;

    init(&q);
    printf("--데이터 추가 단계--\n");
    while(!is_full(&q)){
        printf("정수 입력: ");
        scanf("%d",&element);
        enqueue(&q,element);
        queue_print(&q);
    }
    printf("큐는 포화상태다\n");

    printf("--데이터 삭제 단계--\n");
    while(!is_empty(&q)){
        element=dequeue(&q);
        printf("꺼내진 정수: %d\n",element);
        queue_print(&q);
    }
    printf("큐는 공백상태다.\n");

    return 0;
}