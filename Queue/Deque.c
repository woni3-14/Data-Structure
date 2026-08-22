#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef int element;
typedef struct {
    element data[MAX];
    int front,rear;
} DequeType;

void error(char* message){
    fprintf(stderr,"%s\n",message);
    exit(1);
}

void init(DequeType* q){
    q->front=q->rear=0;
}

int is_empty(DequeType* q){
    return (q->front==q->rear);
}

int is_full(DequeType* q){
    return q->front==(q->rear+1)%MAX;
}

void deque_print(DequeType* q){
    printf("Deque(front=%d,rear=%d)= ",q->front,q->rear);
    if(!is_empty(q)){
        int i=q->front;
        do{
            i=(i+1)%MAX;
            printf("%d | ",q->data[i]);
            if(i==q->rear) break;
        } while(i!=q->front); //i!=q->front 는 그냥 안전장치래..
    }
    printf("\n");
}

void add_rear(DequeType* q,element item){
    if(is_full(q)) error("덱 포화\n");
    else{
        q->rear=(q->rear+1)%MAX;
        q->data[q->rear]=item;
    }
}

void add_front(DequeType* q,element item){
    if(is_full(q)) error("덱 포화\n");
    else{
        q->data[q->front]=item;
        q->front=(q->front-1+MAX)%MAX;
    }
}

element delete_rear(DequeType* q){
    int tmp=q->rear;
    if(is_empty(q)) error("덱 공백\n");
    else{
        q->rear=(q->rear-1+MAX)%MAX;
        return q->data[tmp];
    }
}

element delete_front(DequeType* q){
    if(is_empty(q)) error("덱 공백\n");
    else{
        q->front=(q->front+1)%MAX;
        return q->data[q->front];
    }
}

element get_front(DequeType *q){
    if(is_empty(q)) error("덱 공백\n");
    else{
        return q->data[(q->front+1)%MAX];
    }
}

element get_rear(DequeType* q){
    if(is_empty(q)) error("덱 공백\n");
    else{
        return q->data[q->rear];
    }
}

int main(){
    DequeType q;
    init(&q);

    for(int i=0;i<3;i++){
        add_front(&q,i);
        deque_print(&q);
    }
    for(int i=0;i<3;i++){
        delete_rear(&q);
        deque_print(&q);
    }
    return 0;
}