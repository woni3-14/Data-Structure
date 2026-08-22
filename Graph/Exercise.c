#include <stdio.h>
#include <stdlib.h>

/*
오일러 정리: 모든 정점의 연결된 간선의 수가 짝수이면 오일러 경로 존재.
네트워크: 가충치 그래프
부분 그래프: V와 E의 부분 집합으로 이루어진 그래프
경로: 나열된 정점 간 반드시 간선 존재
단순 경로: 경로 중 반복되는 간선이 없는 경로
사이클: 단순 경로의 시작 정점과 종료 정점이 동일한 경로
연결 그래프: 무방향 G에 있는 모든 정점쌍에 대하여 항상 경로 존재
완전 그래프: 모든 정점이 연결되어 있는 그래프(n개의 정점=>e의 수=n(n-1)/2)

방향 그래프: 모든 진입(진출) 차수의 합=간선의 수;
*/

#define MAX_VERTICES 50
#define TRUE 1
#define FALSE 0

// 인접 행렬을 사용하는 그래프 구조체 정의
typedef struct GraphType {
    int n; // 정점의 개수
    int adj_mat[MAX_VERTICES][MAX_VERTICES];
} GraphType;

// 인접 행렬 버전의 완전 그래프 판별 함수
int is_complete_matrix(GraphType* g) {
    // 정점이 0개이거나 1개인 경우는 기본적으로 완전 그래프로 취급하거나 예외 처리 가능
    if (g->n <= 1) return TRUE;

    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            if (i == j) {
                // 자기 자신으로의 간선(Loop)이 있다면 일반적인 단순 완전 그래프가 아님
                if (g->adj_mat[i][j] != 0) return FALSE;
            } else {
                // 서로 다른 두 정점 사이에 간선이 없다면(0이라면) 완전 그래프가 아님
                if (g->adj_mat[i][j] == 0) return FALSE;
            }
        }
    }
    return TRUE; // 모든 쌍이 연결되어 있다면 TRUE 반환
}

// 인접 리스트의 노드 구조체 정의
typedef struct GraphNode {
    int vertex;
    struct GraphNode* link;
} GraphNode;

// 인접 리스트를 사용하는 그래프 구조체 정의
typedef struct GraphTypeAL {
    int n; // 정점의 개수
    GraphNode* adj_list[MAX_VERTICES];
} GraphTypeAL;

// 인접 리스트 버전의 완전 그래프 판별 함수
int is_complete_list(GraphTypeAL* g) {
    if (g->n <= 1) return TRUE;

    // 모든 정점에 대하여 검사
    for (int i = 0; i < g->n; i++) {
        int degree_count = 0;
        GraphNode* p = g->adj_list[i];

        // 연결 리스트를 끝까지 순회하며 해당 정점의 차수(간선 수)를 계산
        while (p != NULL) {
            degree_count++;
            p = p->link;
        }

        // 완전 그래프라면 자신을 제외한 모든 정점과 연결되어 있어야 하므로
        // 차수가 반드시 n - 1개여야 함 (중복 간선이 없는 단순 그래프 기준)
        if (degree_count != (g->n - 1)) {
            return FALSE;
        }
    }
    return TRUE; // 모든 정점의 차수가 n-1개라면 TRUE 반환
}

// 1. 주어진 정점 v의 진출차수(Out-degree)를 구하는 함수
int get_out_degree(GraphType* g, int v) {
    // 잘못된 정점 인덱스가 들어온 경우 예외 처리
    if (v < 0 || v >= g->n) {
        return -1; 
    }

    int out_degree = 0;
    // 행(Row)은 고정하고 열(Column)을 순회하며 연결된 간선(1)의 개수를 셉니다.
    for (int w = 0; w < g->n; w++) {
        if (g->adj_mat[v][w] == 1) {
            out_degree++;
        }
    }
    return out_degree;
}

// 2. 주어진 정점 v의 진입차수(In-degree)를 구하는 함수
int get_in_degree(GraphType* g, int v) {
    // 잘못된 정점 인덱스가 들어온 경우 예외 처리
    if (v < 0 || v >= g->n) {
        return -1;
    }

    int in_degree = 0;
    // 열(Column)은 고정하고 행(Row)을 순회하며 연결된 간선(1)의 개수를 셉니다.
    for (int u = 0; u < g->n; u++) {
        if (g->adj_mat[u][v] == 1) {
            in_degree++;
        }
    }
    return in_degree;
}

// 테스트를 위한 메인 함수
int main() {
    GraphType g;
    g.n = 3; // 정점의 개수: 3개 (0, 1, 2)

    // 인접 행렬 초기화 (0으로 세팅)
    for (int i = 0; i < g.n; i++) {
        for (int j = 0; j < g.n; j++) {
            g.adj_mat[i][j] = 0;
        }
    }

    /* 방향 간선 예시 설정:
       0 -> 1
       0 -> 2
       1 -> 2
    */
    g.adj_mat[0][1] = 1;
    g.adj_mat[0][2] = 1;
    g.adj_mat[1][2] = 1;

    int target_vertex = 0;
    printf("정점 %d의 진출차수(Out-degree): %d\n", target_vertex, get_out_degree(&g, target_vertex));
    printf("정점 %d의 진입차수(In-degree): %d\n", target_vertex, get_in_degree(&g, target_vertex));

    target_vertex = 2;
    printf("\n정점 %d의 진출차수(Out-degree): %d\n", target_vertex, get_out_degree(&g, target_vertex));
    printf("정점 %d의 진입차수(In-degree): %d\n", target_vertex, get_in_degree(&g, target_vertex));

    return 0;
}