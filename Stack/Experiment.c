#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100

typedef struct {
    char data[MAX];
    int top;
} StackType;

void init(StackType* s){
    s->top=-1;
}

int is_empty(StackType *s){
    return s->top==-1;
}

int is_full(StackType *s){
    return s->top==MAX-1;
}

void push(StackType *s,char item){
    if(is_full(s)){
        fprintf(stderr,"포화 에러\n");
        exit(1);
    }
    s->data[++(s->top)]=item;
}

char pop(StackType* s){
    if(is_empty(s)){
        fprintf(stderr,"공백 에러\n");
        exit(1);
    }
    return s->data[(s->top)--];
}

void change(char* s){
    int n=strlen(s);
    for(int i=0;i<n;i++){
        if(s[i]>='A'&&s[i]<='Z') s[i]=s[i]-32;
    }
}

int main(){
    char str[100];
    printf("문자열을 입력하시오: ");
    scanf("%s",str);
    change(str);

    StackType ST;
    init(&ST);

    int n=strlen(str);
    for(int i=0;i<n;i++){
        push(&ST,str[i]);
    }

    int is_p=1;
    for(int i=0;i<n;i++){
        if(str[i]!=pop(&ST)) {
            is_p=0;
            break;
        }
    }

    if(is_p) printf("회문입니다.\n");
    else printf("회문이 아닙니다.\n");

    return 0;
}