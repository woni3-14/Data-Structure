#include <stdio.h>
#include <stdlib.h>

// 인접 리스트 + DFS
#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 50
int visited[MAX_VERTICES];

typedef struct GraphNode
{
	int vertex;
	struct GraphNode* link;
} GraphNode;

typedef struct GraphType {
	int n;	// 정점의 개수
	GraphNode* adj_list[MAX_VERTICES];
} GraphType;

// 그래프 초기화 
void init(GraphType* g)
{
	int v;
	g->n = 0;
	for (v = 0; v<MAX_VERTICES; v++)
		g->adj_list[v] = NULL;
}

// 정점 삽입 연산
void insert_vertex(GraphType* g, int v)
{
	if (((g->n) + 1) > MAX_VERTICES) {
		fprintf(stderr, "그래프: 정점의 개수 초과");
		return;
	}
	g->n++;
}

// 간선 삽입 연산, v를 u의 인접 리스트에 삽입한다.
void insert_edge(GraphType* g, int u, int v)
{
	GraphNode* node;
	if (u >= g->n || v >= g->n) {
		fprintf(stderr, "그래프: 정점 번호 오류");
		return;
	}
	node = (GraphNode*)malloc(sizeof(GraphNode));
    // 리스트의 맨 앞에 새로운 노드를 끼워 넣음
	node->vertex = v;
	node->link = g->adj_list[u];
	g->adj_list[u] = node;
}

void dfs_list(GraphType* g,int v){
    GraphNode* w;
    visited[v]=TRUE;
    printf("정점 %d -> ",v);
    for(w=g->adj_list[v];w;w=w->link) //인접 정점 탐색
        if(!visited[w->vertex])
            dfs_list(g,w->vertex); //정점 w에서 DFS 새로 시작
}

// 그래프의 모든 노드를 해제하는 함수
void free_graph(GraphType* g) {
    for (int i = 0; i < g->n; i++) {
        GraphNode* p = g->adj_list[i];
        while (p != NULL) {
            GraphNode* temp = p; // 해제할 노드를 임시 저장
            p = p->link;         // 다음 노드로 이동
            free(temp);          // 현재 노드 해제
        }
    }
    // 마지막으로 그래프 구조체 자체 해제
    free(g);
}

int main(){
    GraphType *g;
	g = (GraphType *)malloc(sizeof(GraphType));
	init(g);
	for(int i=0;i<4;i++)

	insert_vertex(g, i);
	insert_edge(g, 0, 1);
	insert_edge(g, 1, 0);
	insert_edge(g, 0, 2);
	insert_edge(g, 2, 0);
	insert_edge(g, 0, 3);
	insert_edge(g, 3, 0);
	insert_edge(g, 1, 2);
	insert_edge(g, 2, 1);
	insert_edge(g, 2, 3);
	insert_edge(g, 3, 2);

    printf("깊이 우선 탐색(리스트)\n");
    dfs_list(g,0);
    printf("\n");
    free_graph(g);
}