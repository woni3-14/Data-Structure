#include <stdio.h>
#include <stdlib.h>

// 명시적 스택을 이용한 DFS 구현

#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 50

// 명시적 스택 구조체 정의
typedef struct {
    int data[MAX_VERTICES];
    int top;
} StackType;

// 스택 초기화
void stack_init(StackType* s) {
    s->top = -1;
}

// 스택이 비어있는지 확인
int is_stack_empty(StackType* s) {
    return (s->top == -1);
}

// 스택이 가득 찼는지 확인
int is_stack_full(StackType* s) {
    return (s->top == (MAX_VERTICES - 1));
}

// 스택에 삽입
void push(StackType* s, int item) {
    if (is_stack_full(s)) return;
    s->data[++(s->top)] = item;
}

// 스택에서 추출
int pop(StackType* s) {
    if (is_stack_empty(s)) return -1;
    return s->data[(s->top)--];
}

// 인접 행렬 그래프 구조체
typedef struct GraphMatrix {
    int n; // 정점의 개수
    int adj_mat[MAX_VERTICES][MAX_VERTICES];
} GraphMatrix;

// 인접 행렬 초기화
void init_mat(GraphMatrix* g) {
    g->n = 0;
    for (int r = 0; r < MAX_VERTICES; r++) {
        for (int c = 0; c < MAX_VERTICES; c++) {
            g->adj_mat[r][c] = 0;
        }
    }
}

// 정점 삽입
void insert_vertex_mat(GraphMatrix* g, int v) {
    if (((g->n) + 1) > MAX_VERTICES) return;
    g->n++;
}

// 간선 삽입 (무방향 그래프 기준)
void insert_edge_mat(GraphMatrix* g, int start, int end) {
    g->adj_mat[start][end] = 1;
    g->adj_mat[end][start] = 1;
}

// [명시적 스택을 이용한 인접 행렬 DFS]
void dfs_mat_stack(GraphMatrix* g, int start) {
    StackType s;
    stack_init(&s);
    
    int visited[MAX_VERTICES] = { FALSE };

    // 시작 정점을 스택에 삽입
    push(&s, start);

    while (!is_stack_empty(&s)) {
        int v = pop(&s);

        // 스택에서 꺼낸 정점이 아직 방문되지 않았다면 방문 처리
        if (!visited[v]) {
            visited[v] = TRUE;
            printf("%d 방문 -> ", v);

            // 재귀 방식과 동일한 순서로 작은 번호부터 방문하기 위해,
            // 인접 정점을 큰 번호(n-1)부터 역순으로 스택에 push합니다.
            for (int w = g->n - 1; w >= 0; w--) {
                if (g->adj_mat[v][w] == 1 && !visited[w]) {
                    push(&s, w);
                }
            }
        }
    }
}

// 인접 리스트의 노드 구조체
typedef struct GraphNode {
    int vertex;
    struct GraphNode* link;
} GraphNode;

// 인접 리스트 그래프 구조체
typedef struct GraphList {
    int n; // 정점의 개수
    GraphNode* adj_list[MAX_VERTICES];
} GraphList;

// 인접 리스트 초기화
void init_list(GraphList* g) {
    g->n = 0;
    for (int v = 0; v < MAX_VERTICES; v++) {
        g->adj_list[v] = NULL;
    }
}

// 정점 삽입
void insert_vertex_list(GraphList* g, int v) {
    if (((g->n) + 1) > MAX_VERTICES) return;
    g->n++;
}

// 간선 삽입 (정점 u에 정점 v를 연결)
void insert_edge_list(GraphList* g, int u, int v) {
    GraphNode* node = (GraphNode*)malloc(sizeof(GraphNode));
    node->vertex = v;
    node->link = g->adj_list[u];
    g->adj_list[u] = node;
}

// [명시적 스택을 이용한 인접 리스트 DFS]
void dfs_list_stack(GraphList* g, int start) {
    StackType s;
    stack_init(&s);

    int visited[MAX_VERTICES] = { FALSE };

    // 시작 정점을 스택에 삽입
    push(&s, start);

    while (!is_stack_empty(&s)) {
        int v = pop(&s);

        if (!visited[v]) {
            visited[v] = TRUE;
            printf("%d 방문 -> ", v);

            // 헤드 노드부터 링크를 따라 순서대로 스택에 push합니다.
            // 리스트의 뒷부분 노드가 먼저 push되고 앞부분 노드가 나중에 push되므로,
            // pop할 때는 리스트의 앞부분(먼저 삽입된/낮은 번호) 노드부터 조사하게 됩니다.
            GraphNode* w = g->adj_list[v];
            while (w != NULL) {
                if (!visited[w->vertex]) {
                    push(&s, w->vertex);
                }
                w = w->link;
            }
        }
    }
}

int main() {
    // --- 1. 인접 행렬 테스트 ---
    GraphMatrix g_mat;
    init_mat(&g_mat);
    for (int i = 0; i < 4; i++) insert_vertex_mat(&g_mat, i);
    
    // 그래프 간선 연결 예시 (0-1, 0-2, 1-3, 2-3)
    insert_edge_mat(&g_mat, 0, 1);
    insert_edge_mat(&g_mat, 0, 2);
    insert_edge_mat(&g_mat, 1, 3);
    insert_edge_mat(&g_mat, 2, 3);

    printf("인접 행렬 명시적 스택 DFS: ");
    dfs_mat_stack(&g_mat, 0);
    printf("끝\n");


    // --- 2. 인접 리스트 테스트 ---
    GraphList g_list;
    init_list(&g_list);
    for (int i = 0; i < 4; i++) insert_vertex_list(&g_list, i);

    // 동일한 간선 연결 (인접 리스트는 무방향일 경우 양쪽에 각각 insert 해야 함)
    insert_edge_list(&g_list, 0, 2); // 0번에 2 연결
    insert_edge_list(&g_list, 0, 1); // 0번에 1 연결 (역순 방문을 위해 작은 번호를 나중에 삽입하여 앞으로 오게 함)
    
    insert_edge_list(&g_list, 1, 3);
    insert_edge_list(&g_list, 1, 0);
    
    insert_edge_list(&g_list, 2, 3);
    insert_edge_list(&g_list, 2, 0);
    
    insert_edge_list(&g_list, 3, 2);
    insert_edge_list(&g_list, 3, 1);

    printf("인접 리스트 명시적 스택 DFS: ");
    dfs_list_stack(&g_list, 0);
    printf("끝\n");

    return 0;
}