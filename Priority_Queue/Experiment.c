#include <stdio.h>
#include <stdlib.h>
#define MAX_ELEMENT 200
#define SIZE 8

typedef struct {
    int key;
}element;

typedef struct {
    element heap[MAX_ELEMENT];
    int heap_size;
} HeapType;

HeapType* create(){
    return (HeapType*)malloc(sizeof(HeapType));
}

void init(HeapType* h){
    h->heap_size=0;
}

void insert_max_heap(HeapType *h,element item){
    int i;
    i=++(h->heap_size);

    while((i!=1)&&(item.key>h->heap[i/2].key)){
        h->heap[i]=h->heap[i/2];
        i/=2;
    }
    h->heap[i]=item;
}

element delete_max_heap(HeapType *h){
    int parent,child;
    element item,temp;

    item=h->heap[1];
    temp=h->heap[(h->heap_size)--];
    parent=1;
    child=2;
    while(child<=h->heap_size){
        if((child<h->heap_size)&&(h->heap[child].key)<h->heap[child+1].key)
            child++;
        if(temp.key>=h->heap[child].key) break;
        h->heap[parent]=h->heap[child];
        parent=child;
        child*=2;
    }
    h->heap[parent]=temp;
    return item;
}

void print_heap(HeapType* h) {
    printf("Heap   : ");
    for (int i = 1; i <= h->heap_size; i++) {
        printf("%d ", h->heap[i].key);
    }
    printf("\n");
}

void print_sorted(element* e){
    printf("Sorted :");
    for(int i=0;i<SIZE;i++){
        if(e[i].key==0) printf("_ ");
        else printf("%d ",e[i].key);
    }
    printf("\n");
}

int main(){
    HeapType* heap = create();
    init(heap);
    element rs[SIZE]={0};

    int data[]={23,56,11,9,40,99,27,34};
    printf("=== Insertion Phase ===\n");
    for (int i = 0; i < SIZE; i++) {
        element e = {data[i]};
        insert_max_heap(heap, e);
        print_heap(heap);
        print_sorted(rs);
    }

    printf("=== Deletion (Sorting) Phase ===\n");
    for(int i=SIZE-1;i>=0;i--){
        rs[i]=delete_max_heap(heap);
        print_heap(heap);
        print_sorted(rs);
    }

    return 0;

}