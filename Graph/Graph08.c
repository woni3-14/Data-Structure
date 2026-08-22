#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX_VERTICES 50

// 브릿지 찾기 함수 작성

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

void print_adj_list(GraphType* g) 
{
	for (int i = 0; i<g->n; i++) {
		GraphNode* p = g->adj_list[i];
		printf("정점 %d의 인접 리스트 ", i);
		while (p!=NULL) {
			printf("-> %d ", p->vertex);
			p = p->link;
		}
		printf("\n");
	}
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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int timer;
int disc[MAX_VERTICES]; // 발견 시간
int low[MAX_VERTICES];  // low-link 값

void findBridges(GraphType* g, int u, int p) {
    disc[u] = low[u] = ++timer;

    GraphNode* curr =g->adj_list[u];
    while (curr != NULL) {
        int v = curr->vertex;

        if (v == p) { // 부모 노드는 무시
            curr = curr->link;
            continue;
        }

        if (disc[v] != 0) { // 이미 방문한 노드 (역방향 간선)
            low[u] = MIN(low[u], disc[v]);
        } else { // 방문하지 않은 노드 (트리 간선)
            findBridges(g,v,u);
            low[u] = MIN(low[u], low[v]);

            // 브리지 판별 조건
            if (low[v] > disc[u]) {
                printf("브리지 발견: %d - %d\n", u, v);
            }
        }
        curr = curr->link;
    }
}

int main(){
    GraphType* g=(GraphType*)malloc(sizeof(GraphType));
    init(g);
    for(int i=0;i<10;i++){
        insert_vertex(g,i);
    }

    insert_edge(g, 0, 1); insert_edge(g,1, 0);
    insert_edge(g, 1, 2); insert_edge(g,2, 1);
    insert_edge(g, 1, 3); insert_edge(g,3, 1);
    insert_edge(g, 2, 4); insert_edge(g,4, 2);
    insert_edge(g, 3, 4); insert_edge(g,4, 3);
    insert_edge(g, 3, 5); insert_edge(g,5, 3); 
    insert_edge(g, 5, 6); insert_edge(g,6, 5);
    insert_edge(g,5, 7); insert_edge(g,7, 5);
    insert_edge(g,6, 7); insert_edge(g,7, 6);
    insert_edge(g, 7, 8); insert_edge(g,8, 7);
    insert_edge(g,7, 9); insert_edge(g,9, 7);

    printf("그래프 내의 브리지:\n");
    findBridges(g, 0, -1); // 0번 노드부터 탐색 시작

    return 0;
}