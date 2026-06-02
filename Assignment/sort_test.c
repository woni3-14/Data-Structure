#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
void bubble_sort(int list[],int n){
    int temp,j;
    for(int i=n-1;i>0;i--){
        for(j=0;j<i;j++)
            if(list[j]>list[j+1])
                SWAP(list[j],list[j+1],temp);
    }
}

void insertion_sort(int list[],int n){
    int key,j;
    for(int i=0;i<n;i++){
        key=list[i];
        for(j=i-1;j>=0&&list[j]>key;j--){
            list[j+1]=list[j]; // 레코드의 오른쪽 이동
        }
        list[j+1]=key;
    }
}

int partition(int list[], int left, int right)
{
	int pivot, temp;
	int low, high;

	low = left;
	high = right + 1;
	pivot = list[left];
	do {
		do
			low++;
		while (list[low]<pivot);
		do
			high--;
		while (list[high]>pivot);
		if (low<high) SWAP(list[low], list[high], temp);
	} while (low<high);

	SWAP(list[left], list[high], temp);
	return high;
}
void quick_sort(int list[], int left, int right)
{
	if (left<right) {
		int q = partition(list, left, right);
		quick_sort(list, left, q - 1);
		quick_sort(list, q + 1, right);
	}
}

int sorted[MAX_SIZE]; // 추가 공간이 필요

void merge(int list[],int left,int mid,int right){
    int i=left,j=mid+1,k=left,l;
    while(i<=mid&&j<=right){
        if(list[i]<=list[j]) sorted[k++]=list[i++];
        else sorted[k++]=list[j++];
    }
    if(i>mid)
        for(l=j;l<=right;l++)
            sorted[k++]=list[l];
    else 
        for(l=i;l<=mid;l++)
            sorted[k++]=list[l];
    
    for(l=left;l<=right;l++)
        list[l]=sorted[l];
}

void merge_sort(int list[], int left, int right)
{
	int mid;
	if (left<right) {
		mid = (left + right) / 2;     /* 리스트의 균등 분할 */
		merge_sort(list, left, mid);    /* 부분 리스트 정렬 */
		merge_sort(list, mid + 1, right); /* 부분 리스트 정렬 */
		merge(list, left, mid, right);    /* 합병 */
	}
}

// 힙
#define MAX_ELEMENT 200

typedef struct{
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
// 힙 코드 끝

void heap_sort(element a[],int n){
    int i;
    HeapType* h;

    h=create();
    init(h);
    for(int i=0;i<n;i++){
        insert_max_heap(h,a[i]);
    }
    for(int i=(n-1);i>=0;i--){
        a[i]=delete_max_heap(h);
    }
    free(h);
}

int main() {
    // 1. 파일 포인터 선언
    FILE *fp;
    char data[]={};

    // 2. 파일 열기 (쓰기 모드 "w")
    // 이 순간 프로그램이 있는 폴더에 'buble_sort.out'이라는 파일이 자동으로 생성됩니다.
    fp = fopen("buble_sort.out", "w"); 
    
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    // 3. 파일에 내용 쓰기 (printf랑 사용법이 똑같습니다! 앞에 fp만 추가됨)
    fprintf(fp, "--- 버블 정렬 결과 ---\n");
    for (int i = 0; i < 50000; i++) {
        fprintf(fp, "%s\n", data[i]); // 정렬된 문자열 배열 데이터를 파일에 한 줄씩 기록
    }

    // 4. 파일 닫기 (반드시 닫아주어야 파일이 정상적으로 저장됩니다)
    fclose(fp);

    return 0;
}