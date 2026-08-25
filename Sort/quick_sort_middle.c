#include <stdio.h>

// 두 변수의 값을 바꾸는 매크로 함수
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

// 퀵 정렬 함수
void quick_sort(int list[], int left, int right) {
    // 정렬할 범위가 원소 1개 이하이면 재귀 종료
    if (left >= right) return;

    // [핵심] 정중앙 인덱스에 위치한 값을 피봇으로 설정
    int pivot = list[(left + right) / 2]; 
    int i = left;
    int j = right;
    int temp;

    // 피봇을 기준으로 좌우 엇갈릴 때까지 반복 양방향 스캔
    while (i <= j) {
        // 왼쪽(i)에서는 피봇보다 크거나 같은 값을 찾을 때까지 전진
        while (list[i] < pivot) i++;
        
        // 오른쪽(j)에서는 피봇보다 작거나 같은 값을 찾을 때까지 후진
        while (list[j] > pivot) j--;

        // 만약 i와 j가 서로 교차(역전)되지 않았다면 두 원소의 위치를 교환
        if (i <= j) {
            SWAP(list[i], list[j], temp);
            i++; // 다음 원소 조사를 위해 이동
            j--; // 다음 원소 조사를 위해 이동
        }
    }

    // 포인터가 교차된 후 분할된 두 개의 부분 배열에 대해 각각 재귀 호출
    // 현재 구조에서 j는 왼쪽 영역의 끝, i는 오른쪽 영역의 시작점이 됨
    if (left < j)  quick_sort(list, left, j);
    if (i < right) quick_sort(list, i, right);
}

int main() {
    int arr[] = {5, 3, 8, 4, 1, 7, 2, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("정렬 전: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    quick_sort(arr, 0, n - 1);

    printf("정렬 후: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    return 0;
}