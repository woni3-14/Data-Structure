// 괄호 검사 알고리즘

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STACK_SIZE 100

typedef char element;
typedef struct {
    element data[MAX_STACK_SIZE];
    int top;
} StackType;

void init_stack(StackType *s){
    s->top=-1;
}

int is_empty(StackType* s){
    return (s->top==-1);
}

int is_full(StackType* s){
    return (s->top==MAX_STACK_SIZE-1);
}

void push(StackType* s,element item){
    if(is_full(s)){
        fprintf(stderr,"스택 포화 에러\n");
        exit(1);
    }
    else s->data[++(s->top)]=item;
}

element pop(StackType* s){
    if(is_empty(s)){
        fprintf(stderr,"스택 공백 에러\n");
        exit(1);
    }
    else return s->data[(s->top)--];
}

element peek(StackType* s){
    if(is_empty(s)){
        fprintf(stderr,"스택 공백 에러\n");
        exit(1);
    }
    else return s->data[s->top];
}

/*int check_matching(const char *in){
    StackType s;
    init_stack(&s);

    for(int i=0;in[i]!='\0';i++){
        char ch=in[i];
        if(ch=='('||ch=='{'||ch=='['){
            push(&s,ch);
        }
        else if(ch==')'||ch=='}'||ch==']'){
            if(is_empty(&s)){
                printf("오류\n");
                return 0;
            }
            else if((ch==')'&&peek(&s)!='(')||
                    (ch=='}'&&peek(&s)!='{')||
                    (ch==']'&&peek(&s)!='['))
            {
                printf("오류\n");
                return 0;
            }
            else pop(&s);
        }
    }
    if(!is_empty(&s)) {
        printf("오류\n");
        return 0;
    }
    return 1;
}*/ // 내가 만든 괄호 검사 코드

int check_matching(const char* in){
    StackType s;
    char ch,op_ch;
    int i,n=strlen(in);
    init_stack(&s);

    for(i=0;i<n;i++){
        ch=in[i];
        switch(ch){
        case '(': case '{': case '[':
                push(&s,ch);
                break;
        case ')': case '}': case ']': 
                if(is_empty(&s)) return 0;
                else{
                    op_ch=pop(&s);
                    if((op_ch=='('&&ch!=')')||
                        (op_ch=='{'&&ch!='}')||
                        (op_ch=='['&&ch!=']')) return 0;
                    break;
                }
        }

    }
    if(!is_empty(&s)) return 0;
    return 1;
}

int main(){
    char str1[]="(a,(b)";
    char str2[]="a(b)c)";
    char str3[]="a{b(c[d]e}f)";
    char correct[]="{A[(i+1)]=0;}";

    if(check_matching(str1)) printf("%s 괄호검사성공\n",str1);
    else printf("%s 괄호검사실패\n",str1);

    if(check_matching(str2)) printf("%s 괄호검사성공\n",str2);
    else printf("%s 괄호검사실패\n",str2);

    if(check_matching(str3)) printf("%s 괄호검사성공\n",str3);
    else printf("%s 괄호검사실패\n",str3);

    if(check_matching(correct)) printf("%s 괄호검사성공\n",correct);
    else printf("%s 괄호검사실패\n",correct);

    return 0;
}