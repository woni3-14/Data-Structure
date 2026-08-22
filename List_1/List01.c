// 노드X 리스트 구현
#include <stdio.h>
#include <stdlib.h>

#define MAX_LIST_SIZE 100

typedef int element;
typedef struct{
    element array[MAX_LIST_SIZE];
    int size;
} ArrayListTipe;

void error(char *message) {
    fprintf(stderr,"%s\n",message);
    exit(1);
}

void init(ArrayListTipe *L){
    L->size=0;
}

int is_empty(ArrayListTipe *L){
    return L->size==0;
}

int is_full(ArrayListTipe *L){
    return L->size==MAX_LIST_SIZE;
}

element get_entry(ArrayListTipe *L,int pos){
    if(pos<0||pos>=L->size) error("position error") ;
    return L->array[pos];
}

void print_list(ArrayListTipe *L){
    int i;
    for(i=0;i<L->size;i++){
        printf("%d->",L->array[i]);
    }
    printf("\n");
}

void insert_last(ArrayListTipe *L,element item){
    if(L->size>=MAX_LIST_SIZE){
        error("list overflow");
    }
    L->array[L->size++]=item;
}

void insert(ArrayListTipe *L,int pos,element item){
    if(!is_full(L)&&(pos>=0)&&(pos<=L->size)){
        for(int i=(L->size-1);i>=pos;i--){
            L->array[i+1]=L->array[i];
        }
        L->array[pos]=item;
        L->size++;
    }
}

element delete(ArrayListTipe *L,int pos){
    element item;

    if(pos<0||pos>=L->size)
        error("position error");
    item=L->array[pos];
    for(int i=pos;i<(L->size-1);i++)  {
        L->array[i]=L->array[i+1];
    }
    L->size--;
    return item;
}

int main(){
    ArrayListTipe list;

    init(&list);
    insert(&list,0,10);     print_list(&list);
    insert(&list,0,20);     print_list(&list);
    insert(&list,0,30);     print_list(&list);
    insert_last(&list,40);      print_list(&list);
    delete(&list,0);        print_list(&list);

    return 0;
}