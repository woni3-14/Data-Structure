#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define SWAP(x,y,t) ((t)=(x), (x)=(y), (y)=(t))

void selection_sort(int list[],int n){
    int i,j,least,temp;
    for(i=0;i<n-1;i++) {
        least=i;
        for(j=i+1;j<n;j++) // 최솟값 탐색
            if(list[j]<list[least]) least=j;
        SWAP(list[i],list[least],temp);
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

void bubble_sort(int list[],int n){
    int temp,j;
    for(int i=n-1;i>0;i--){
        for(j=0;j<i;j++)
            if(list[j]>list[j+1])
                SWAP(list[j],list[j+1],temp);
    }
}

// 쉘 정렬
void inc_insertion_sort(int list[],int first,int last,int gap){
    int key,j;
    for(int i=first+gap;i<=last;i+=gap){
        key=list[i];
        for(j=i-gap;j>=first&&key<list[j];j-=gap)
            list[j+gap]=list[j];
        list[j+gap]=key;
    }
}

void shell_sort(int list[],int n){
    int gap;
    for(gap=n/2;gap>0;gap/=2){
        if((gap%2)==0) gap++;
        for(int i=0;i<gap;i++)
            inc_insertion_sort(list,i,n-1,gap);
    }
}

// 합병 정렬 프로그램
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
		while (list[low]<pivot&&low<=right);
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

int main(){
    
    int n=MAX_SIZE;
    srand(time(NULL));

    int list[6] = {5, 1, 2, 3, 4, -999}; 
    for(int i=0;i<5;i++){
        printf("%d ",list[i]);
    }// 유효 데이터는 앞의 5개, 뒤에는 -999 배치
    puts("");
    quick_sort(list, 0, 4); // 0번부터 4번 인덱스까지만 정렬 시도
    for(int i=0;i<5;i++){
        printf("%d ",list[i]);
    }
    puts("");
    
    return 0;
}

