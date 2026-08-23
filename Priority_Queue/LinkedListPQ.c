// 정렬된 연결 리스트를 이용한 우선순위 큐

#include <stdio.h>
#include <stdlib.h>

// 우선순위 큐의 노드 구조체 정의
typedef struct Node {
    int data;           // 데이터 (우선순위 기준)
    struct Node* next;  // 다음 노드를 가리키는 포인터
} Node;

// 우선순위 큐 구조체 정의 (헤드 포인터 관리)
typedef struct {
    Node* head;
} PriorityQueue;

// 1. 초기화 연산 (Initialize)
void init(PriorityQueue* pq) {
    pq->head = NULL;
}

// 큐가 비어있는지 확인 (Is_Empty)
int is_empty(PriorityQueue* pq) {
    return (pq->head == NULL);
}

// 2. 삽입 연산 (Insert) - 오름차순 정렬 상태를 유지하며 삽입
void insert(PriorityQueue* pq, int value) {
    // 새 노드 생성
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "메모리 할당 오류\n");
        return;
    }
    new_node->data = value;
    new_node->next = NULL;

    // Case 1: 큐가 비어있거나, 새 노드가 현재 head보다 우선순위가 높은(값이 작은) 경우
    if (pq->head == NULL || value < pq->head->data) {
        new_node->next = pq->head;
        pq->head = new_node;
        return;
    }

    // Case 2: 올바른 삽입 위치를 찾기 위해 트래버셜(순회)
    Node* curr = pq->head;
    // 다음 노드가 존재하고, 다음 노드의 데이터가 새 데이터보다 작을 때까지만 이동
    while (curr->next != NULL && curr->next->data < value) {
        curr = curr->next;
    }

    // 링크 연결 (curr 노드 뒤에 새 노드 삽입)
    new_node->next = curr->next;
    curr->next = new_node;
}

// 3. 조회 연산 (Peek) - 맨 앞(head) 노드의 데이터 확인
int peek(PriorityQueue* pq) {
    if (is_empty(pq)) {
        fprintf(stderr, "오류: 우선순위 큐가 비어있습니다.\n");
        return -1;
    }
    return pq->head->data;
}

// 4. 삭제 연산 (Delete) - 맨 앞(head) 노드를 제거하고 데이터 반환
int delete_min(PriorityQueue* pq) {
    if (is_empty(pq)) {
        fprintf(stderr, "오류: 우선순위 큐가 비어있습니다.\n");
        return -1;
    }

    Node* temp = pq->head;       // 삭제할 노드 기억
    int min_value = temp->data;  // 반환할 값 저장

    pq->head = pq->head->next;   // head를 다음 노드로 이동
    free(temp);                  // 메모리 해제

    return min_value;
}

// 큐의 현재 상태 출력 함수
void print_pq(PriorityQueue* pq) {
    printf("현재 큐 상태 (정렬된 리스트): ");
    Node* curr = pq->head;
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }
    printf("NULL\n");
}

int main() {
    PriorityQueue pq;
    init(&pq);

    printf("--- 데이터 삽입 (자동 정렬) ---\n");
    insert(&pq, 35);
    insert(&pq, 10);
    insert(&pq, 25);
    insert(&pq, 5);
    insert(&pq, 15);
    print_pq(&pq); // 5 -> 10 -> 15 -> 25 -> 35 -> NULL 형태로 출력됨

    printf("\n--- 최우선 순위 데이터 확인 (Peek) ---\n");
    printf("가장 작은 값: %d\n", peek(&pq));

    printf("\n--- 데이터 삭제 (Delete) ---\n");
    printf("삭제된 값: %d\n", delete_min(&pq)); // 5 삭제
    print_pq(&pq);

    printf("삭제된 값: %d\n", delete_min(&pq)); // 10 삭제
    print_pq(&pq);

    // 메모리 정리 (남은 노드가 있다면 해제)
    while (!is_empty(&pq)) {
        delete_min(&pq);
    }

    return 0;
}