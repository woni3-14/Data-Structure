// 히프 정렬 프로그램 (최대 히프)

#include <stdio.h>

// 두 원소의 값을 바꾸는 함수
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 힙 재구성 함수 (Heapify): 특정 노드를 기준으로 최대 힙 규칙을 만족하도록 내려보냄
void heapify(int arr[], int n, int i) {
    int largest = i;        // 부모 노드를 일단 가장 큰 노드로 설정
    int left = 2 * i + 1;   // 왼쪽 자식 노드의 인덱스 (0번 인덱스 기준)
    int right = 2 * i + 2;  // 오른쪽 자식 노드의 인덱스

    // 왼쪽 자식이 존재하고, 부모보다 크다면 largest 갱신
    if (left < n && arr[left] > arr[largest])
        largest = left;

    // 오른쪽 자식이 존재하고, 현재까지 가장 큰 값보다 크다면 largest 갱신
    if (right < n && arr[right] > arr[largest])
        largest = right;

    // 부모 노드보다 큰 자식 노드가 발견되었다면 위치를 교환하고 재귀 호출
    if (largest != i) {
        swap(&arr[i], &arr[largest]);

        // 자리가 바뀐 자식 서브트리에 대해 다시 heapify 수행
        heapify(arr, n, largest);
    }
}

// 힙 정렬 메인 함수
void heapSort(int arr[], int n) {
    // 1단계: 초기 입력 배열을 최대 힙(Max Heap) 구조로 빌드
    // 자식이 있는 가장 마지막 부모 노드(n / 2 - 1)부터 루트 노드(0)까지 역순으로 진행
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // 2단계: 힙에서 하나씩 요소를 추출하며 정렬 진행
    for (int i = n - 1; i > 0; i--) {
        // 루트(최댓값)를 현재 힙의 가장 마지막 원소와 교환
        swap(&arr[0], &arr[i]);

        // 정렬이 완료된 마지막 원소를 제외하고, 줄어든 크기(i)만큼 다시 최대 힙 재구성
        heapify(arr, i, 0);
    }
}

// 배열 출력 함수
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {25, 4, 16, 1, 15, 20};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전 배열: ");
    printArray(arr, n);

    heapSort(arr, n);

    printf("정렬 후 배열: ");
    printArray(arr, n);

    return 0;
}