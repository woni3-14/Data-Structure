// 최소 우선순위 큐 배열 구현

#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// 우선순위 큐 구조체 정의
typedef struct {
    int data[MAX_SIZE];
    int size;
} PriorityQueue;

// 1. 초기화 연산 (Initialize)
void init(PriorityQueue* pq) {
    pq->size = 0;
}

// 큐가 비어있는지 확인 (Is_Empty)
int is_empty(PriorityQueue* pq) {
    return (pq->size == 0);
}

// 큐가 가득 찼는지 확인 (Is_Full)
int is_full(PriorityQueue* pq) {
    return (pq->size == MAX_SIZE);
}

// 2. 삽입 연산 (Insert)
// 정렬되지 않은 배열이므로 맨 끝에 그냥 집어넣습니다.
void insert(PriorityQueue* pq, int value) {
    if (is_full(pq)) {
        fprintf(stderr, "오류: 우선순위 큐가 가득 찼습니다.\n");
        return;
    }
    pq->data[pq->size] = value;
    pq->size++;
}

// 3. 조회 연산 (Peek / Find Min)
// 가장 우선순위가 높은(값이 가장 작은) 요소를 찾아 반환합니다.
int peek(PriorityQueue* pq) {
    if (is_empty(pq)) {
        fprintf(stderr, "오류: 우선순위 큐가 비어있습니다.\n");
        return -1;
    }

    int min_idx = 0;
    // 전체 배열을 탐색하며 최솟값의 인덱스를 찾음
    for (int i = 1; i < pq->size; i++) {
        if (pq->data[i] < pq->data[min_idx]) {
            min_idx = i;
        }
    }
    return pq->data[min_idx];
}

// 4. 삭제 연산 (Delete)
// 가장 우선순위가 높은 요소를 찾아서 제거하고 반환합니다.
int delete_min(PriorityQueue* pq) {
    if (is_empty(pq)) {
        fprintf(stderr, "오류: 우선순위 큐가 비어있습니다.\n");
        return -1;
    }

    int min_idx = 0;
    // 1) 가장 우선순위가 높은(최솟값) 요소 탐색
    for (int i = 1; i < pq->size; i++) {
        if (pq->data[i] < pq->data[min_idx]) {
            min_idx = i;
        }
    }

    int min_value = pq->data[min_idx];

    // 2) 데이터 삭제 후 빈자리 메우기
    // 정렬 순서가 상관없으므로, 맨 마지막 요소를 삭제된 위치로 가져오고 크기를 줄입니다.
    pq->data[min_idx] = pq->data[pq->size - 1];
    pq->size--;

    return min_value;
}

// 큐의 현재 상태 출력 함수
void print_pq(PriorityQueue* pq) {
    printf("현재 큐 상태 (정렬되지 않음): [ ");
    for (int i = 0; i < pq->size; i++) {
        printf("%d ", pq->data[i]);
    }
    printf("]\n");
}

int main() {
    PriorityQueue pq;
    init(&pq);

    printf("--- 데이터 삽입 ---\n");
    insert(&pq, 35);
    insert(&pq, 10);
    insert(&pq, 25);
    insert(&pq, 5);
    insert(&pq, 15);
    print_pq(&pq);

    printf("\n--- 최우선 순위 데이터 확인 (Peek) ---\n");
    printf("가장 작은 값(우선순위 최고): %d\n", peek(&pq));

    printf("\n--- 데이터 삭제 (Delete) ---\n");
    printf("삭제된 값: %d\n", delete_min(&pq)); // 5 삭제 (맨 뒤의 15가 5의 자리로 이동)
    print_pq(&pq);

    printf("삭제된 값: %d\n", delete_min(&pq)); // 10 삭제
    print_pq(&pq);

    return 0;
}