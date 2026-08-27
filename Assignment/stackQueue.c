#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef int element;
typedef struct StackType{
    element data[MAX];
    int top;
}StackType;

typedef struct StackQue{
    StackType stack1,stack2;
    int count;
}StackQue;

StackQue sq;

void error(char* message){
    fprintf(stderr,"%s\n",message);
    exit(1);
}

void init(StackType* s){
    s->top=-1;
}

int is_empty(StackType* s){
    if(s->top==-1) return 1;
    else  return 0;
}

int is_full(StackType* s){
    if(s->top==MAX-1) return 1;
    else return 0;
}

void push(StackType* s,element data){
    if(is_full(s)) error("스택 포화 에러\n");
    else s->data[++(s->top)]=data;
}

element pop(StackType* s){
    if(is_empty(s)) error("스택 공백 에러\n");
    else return s->data[(s->top)--];
}

void print_St(StackType* s){
    if(is_empty(s)) printf("[bottom -> top]: (empty)\n");
    else {
        printf("[bottom -> top]: ");
        for(int i=0;i<=s->top;i++) 
            printf("%d ",s->data[i]);
        printf("\n");
    }
}

void init_StackQue(){
    init(&sq.stack1);
    init(&sq.stack2);
    sq.count=0;
}

int is_full_StackQue(){
    return sq.count==MAX;
}
int is_empty_StackQue(){
    return sq.count==0;
}

void enqueue(element data){
    printf("[ENQUEUE] %d\n",data);

    if(is_full_StackQue()) error("큐 포화 에러\n");
    push(&sq.stack1,data);
    sq.count++;

    printf("stack1 ");
    print_St(&sq.stack1);
    printf("stack2 ");
    print_St(&sq.stack2);
    printf("\n");
}

element dequeue(){
    printf("[DEQUEUE]\n");

    if(is_empty_StackQue()) error("큐 공백 에러\n");

    if(is_empty(&sq.stack2)){
        while(!is_empty(&sq.stack1))
            push(&sq.stack2,pop(&sq.stack1));
    }
    element tmp=pop(&sq.stack2);
    sq.count--;
    
    printf("Returned: %d\n",tmp);
    printf("stack1 ");
    print_St(&sq.stack1);
    printf("stack2 ");
    print_St(&sq.stack2);
    printf("\n");
    
    return tmp;
}

int main(){
    int operations[]={10,20,30,-1,40,50,-1,-1,60,-1,-1,-1};
    int size=sizeof(operations)/sizeof(operations[0]);

    init_StackQue();

    printf("입력값 (양의 정수:enqueue, -1:dequeue): { 10 20 30 -1 40 50 -1 -1 60 -1 -1 -1 }\n");
    printf("\n");
    for(int i=0;i<size;i++){
        if(operations[i]==-1) dequeue();
        else enqueue(operations[i]);
    }

    return 0;
}