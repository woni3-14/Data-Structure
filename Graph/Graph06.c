#include <stdio.h>
#include <stdlib.h>

// 리스트 그래프, 큐로 BFS 탐색
// + 진입 차수, 진출 차수

#define MAX_QUEUE_SIZE 10
typedef int element;
typedef struct { // 큐 타입
	element  queue[MAX_QUEUE_SIZE];
	int  front, rear;
} QueueType;

// 오류 함수
void error(char *message)
{
	fprintf(stderr, "%s\n", message);
	exit(1);
}

// 공백 상태 검출 함수
void queue_init(QueueType *q)
{
	q->front = q->rear = 0;
}

// 공백 상태 검출 함수
int is_empty(QueueType *q)
{
	return (q->front == q->rear);
}

// 포화 상태 검출 함수
int is_full(QueueType *q)
{
	return ((q->rear + 1) % MAX_QUEUE_SIZE == q->front);
}

// 삽입 함수
void enqueue(QueueType *q, element item)
{
	if (is_full(q))
		error("큐가 포화상태입니다");
	q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
	q->queue[q->rear] = item;
}

// 삭제 함수
element dequeue(QueueType *q)
{
	if (is_empty(q))
		error("큐가 공백상태입니다");
	q->front = (q->front + 1) % MAX_QUEUE_SIZE;
	return q->queue[q->front];
}

// 인접 리스트 + BFS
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

void bfs_list(GraphType* g,int v){
    GraphNode* w;
    QueueType q;
    queue_init(&q);

    visited[v]=TRUE;
    printf("%d 방문 -> ",v);
    enqueue(&q,v);
    while(!is_empty(&q)){
        v=dequeue(&q);
        for(w=g->adj_list[v];w;w=w->link)
            if(!visited[w->vertex]){
                 visited[w->vertex]=TRUE;
                 printf("%d 방문 -> ",w->vertex);
                 enqueue(&q,w->vertex);
            }
    }
}

void free_graph(GraphType* g) {
    for (int i = 0; i < g->n; i++) {
        GraphNode* p = g->adj_list[i];
        while (p != NULL) {
            GraphNode* temp = p; 
            p = p->link;         
            free(temp);         
        }
    }
    free(g);
}

int get_indgree(GraphType* g,int v){
    int count=0;
    for(int i=0;i<g->n;i++){
        for(GraphNode* p=g->adj_list[i];p;p=p->link){
            if(p->vertex==v) count++;
        }
    }
    return count;
}

int get_outdgree(GraphType* g,int v){
    int count=0;
    for(GraphNode* p=g->adj_list[v];p;p=p->link)
        count++;
    return count;
}

int main(){
    GraphType *g;
	g = (GraphType *)malloc(sizeof(GraphType));
	init(g);
	for(int i=0;i<6;i++)
        insert_vertex(g, i);
	insert_edge(g,0,2);
	insert_edge(g,2,1);
	insert_edge(g,2,3);
    insert_edge(g,2,5);
    insert_edge(g,3,5);
	insert_edge(g,0,4);
	insert_edge(g,4,5);
	insert_edge(g,1,5);

    for(int i=0;i<g->n;i++){
        printf("정점 %d의 진입 차수: %d\n",i,get_indgree(g,i));
        printf("정점 %d의 진출 차수: %d\n\n",i,get_outdgree(g,i));
    }

    printf("너비 우선 탐색(리스트)\n");
    bfs_list(g,0);
    printf("\n");
    free_graph(g);
}
// 인접 리스트에서 맨 앞에 노드 삽입-> 가장 나중에 추가한 간선이 가장 먼저 탐색