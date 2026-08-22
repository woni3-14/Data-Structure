#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 20

typedef struct {
    char data[MAX];
    int front,rear;
} DequeType;

void init(DequeType* q){
    q->front=q->rear=0;
}

void error(char* message){
    fprintf(stderr,"%s\n",message);
    exit(1);
}

int is_empty(DequeType* q){
    return q->front==q->rear;
}

int is_full(DequeType* q){
    return q->front==(q->rear+1)%MAX;
}

/*void dq_print(DequeType* q){
    printf("DEQUE(front=%d,rear=%d) = ",q->front,q->rear);
    int i=q->front;
    do{
        i=(i+1)%MAX;
        printf("%c | ",q->data[i]);
        if(i==q->rear) break;
    } while(i!=q->front);
    printf("\n");
}*/ // 이 코드 구려

void dq_print(DequeType* q) {
    printf("DEQUE(front=%d, rear=%d) = ", q->front, q->rear);
    
    // 덱이 비어있는 경우(front == rear)에는 더 이상 문자를 출력하지 않음
    if (q->front != q->rear) {
        int i = q->front;
        while (i != q->rear) {
            i = (i + 1) % MAX;
            printf("%c | ", q->data[i]);
        }
    }
    
    printf("\n");
}

void endeque(DequeType* q,char item){
    if(is_full(q)) error("덱 포화\n");
    else{
        q->rear=(q->rear+1)%MAX;
        q->data[q->rear]=item;
    }
}

char delete_front(DequeType* q){
    if(is_empty(q)) error("덱 공백\n");
    else{
        q->front=(q->front+1)%MAX;
        return q->data[q->front];
    }
}

char delete_rear(DequeType* q){
    char tmp=q->data[q->rear];
    if(is_empty(q)) error("덱 공백\n");
    else{
        q->rear=(q->rear-1+MAX)%MAX;
        return tmp;
    }
}

int main(){
    char str[MAX];
    printf("문자열을 입력하시오: ");
    scanf("%s",str);

    DequeType q;
    init(&q);

    for(int i=0;str[i]!='\0';i++){
        endeque(&q,str[i]);
        dq_print(&q);
    }

    int is_p=1;

    while(!is_empty(&q)){
        char tmp=delete_front(&q);
        if(is_empty(&q)) break;
        dq_print(&q);

        if(tmp!=delete_rear(&q)) is_p=0;
        dq_print(&q);
    }

    if(is_p) printf("회문\n");
    else printf("회문이 아님\n");

    return 0;
}