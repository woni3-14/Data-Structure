#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define NAME_SIZE 20
#define SWAP(x,y,t) ((t)=(x), (x)=(y), (y)=(t))

typedef struct{
    int key;
    char name[NAME_SIZE];
} record;

void insertion_sort(record list[],int n){
    int key,j;
    for(int i=0;i<n;i++){
        record tmp=list[i];
        key=list[i].key;
        for(j=i-1;j>=0&&list[j].key>key;j--){
            list[j+1]=list[j]; // 레코드의 오른쪽 이동
        }
        list[j+1]=tmp;
    }
}

// 동적 연결 리스트 삽입 정렬
typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

// 연결 리스트 삽입 정렬 함수
ListNode* insertion_sort(ListNode* head) {
    ListNode* sorted = NULL; // 정렬된 리스트의 시작점
    ListNode* current = head;

    while (current != NULL) {
        ListNode* next_node = current->next; // 다음 원소 미리 저장

        // 1. 정렬된 리스트가 비어있거나, 현재 노드가 정렬된 리스트의 첫 번째보다 작을 때
        if (sorted == NULL || sorted->data >= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            // 2. 정렬된 리스트 내부에서 적절한 위치를 탐색
            ListNode* temp = sorted;
            while (temp->next != NULL && temp->next->data < current->data) {
                temp = temp->next;
            }
            // 적절한 위치에 삽입
            current->next = temp->next;
            temp->next = current;
        }

        current = next_node; // 다음 정렬되지 않은 원소로 이동
    }

    return sorted; // 정렬된 리스트의 헤드 반환
}

// 리스트 출력 함수
void print_list(ListNode* head) {
    for (ListNode* p = head; p != NULL; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL\n");
}

// 3-median quick sort

// SWAP 매크로 정의
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

// 파티션 함수는 기존과 동일하게 사용 가능합니다.
int partition(int list[], int left, int right)
{
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left]; // 이제 list[left]에는 세 값 중 중간값이 담겨 있습니다.
    
    do {
        do low++; while (list[low] < pivot && low <= right);
        do high--; while (list[high] > pivot);
        if (low < high) SWAP(list[low], list[high], temp);
    } while (low < high);

    SWAP(list[left], list[high], temp);
    return high;
}

// 3-중간값 선택 함수
void median_of_three(int list[], int left, int right)
{
    int mid = (left + right) / 2;
    int temp;

    // 세 원소 정렬 (간단한 비교문들)
    if (list[left] > list[mid]) SWAP(list[left], list[mid], temp);
    if (list[left] > list[right]) SWAP(list[left], list[right], temp);
    if (list[mid] > list[right]) SWAP(list[mid], list[right], temp);

    // 이제 list[mid]가 중간값이므로, 이를 list[left]와 교환하여 피벗으로 설정
    SWAP(list[left], list[mid], temp);
}

void quick_sort(int list[], int left, int right)
{
    if (left < right) {
        // 분할 전에 3-중간값 선택 수행
        median_of_three(list, left, right);
        
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

int main(){

}