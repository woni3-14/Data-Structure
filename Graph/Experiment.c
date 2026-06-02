#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50
#define TRUE 1
#define FALSE 0

typedef struct GraphType{
    int n; //정점의 개수
    int adj_mat[MAX_VERTICES][MAX_VERTICES];
} GraphType;

void init(GraphType* g){
    int r,c;
    g->n=0;
    for(r=0;r<MAX_VERTICES;r++){
        for(c=0;c<MAX_VERTICES;c++){
            g->adj_mat[r][c]=0;
        }
    }
}

void insert_vertex(GraphType* g,int v){
    if(((g->n)+1)>MAX_VERTICES){
        fprintf(stderr,"그래프: 정점의 개수 초과\n");
        return ;
    }
    g->n++;
}

//무방향 그래프
void insert_edge(GraphType* g,int start,int end){
    if(start>=g->n||end>=g->n){
        fprintf(stderr,"그래프: 정점 번호 오류");
        return;
    }
    g->adj_mat[start][end]=1;
    g->adj_mat[end][start]=1;
}

void print_adj_mat(GraphType* g)
{
	for (int i = 0; i < g->n; i++) {
		for (int j = 0; j < g->n; j++) {
			printf("%2d ", g->adj_mat[i][j]);
		}
		printf("\n");
	}
}

void dfs_mat(GraphType* g,int v,int visited[]){
    int w;
    visited[v]=TRUE;
    printf("정점 %d -> ",v);
    for(w=0;w<g->n;w++)
        if(g->adj_mat[v][w]&&!visited[w])
            dfs_mat(g,w,visited);
}

int is_connected(GraphType* g,int visited[]){
    for(int i=0;i<g->n;i++){
        if(visited[i]==0){
            return 0;
        }
    }
    return 1;
}

void make_connected_graph(GraphType* g)
{
init(g);
for (int i = 0; i < 8; i++)
insert_vertex(g, i);
insert_edge(g, 0, 1);
insert_edge(g, 1, 2);
insert_edge(g, 2, 3);
insert_edge(g, 3, 4);
insert_edge(g, 4, 5);
insert_edge(g, 5, 6);
insert_edge(g, 6, 7);
// 추가 간선
insert_edge(g, 0, 2);
insert_edge(g, 2, 5);
insert_edge(g, 3, 6);
}


void make_disconnected_graph(GraphType* g)
{
init(g);
for (int i = 0; i < 8; i++)
    insert_vertex(g, i);

// 컴포넌트 1: 0-1-2-3
insert_edge(g, 0, 1);
insert_edge(g, 1, 2);
insert_edge(g, 2, 3);

// 컴포넌트 2: 4-5
insert_edge(g, 4, 5);

// 컴포넌트 3: 6-7
insert_edge(g, 6, 7);
}

int main(){
    GraphType* cg=(GraphType*)malloc(sizeof(GraphType));
    GraphType* dcg=(GraphType*)malloc(sizeof(GraphType));

    make_connected_graph(cg);
    make_disconnected_graph(dcg);

    for(int i=0;i<8;i++){
        printf("시작 정점 %d\n",i);

        printf("방문 순서: ");
        int visited[MAX_VERTICES]={0};
        dfs_mat(cg,i,visited);
        printf("끝\n");
        if(is_connected(cg,visited)){
            printf("결과: 연결 그래프입니다.\n");
        }
        else{
            printf("결과: 비연결 그래프입니다.\n");
            printf("방문하지 않은 정점: ");
            for(int i=0;i<cg->n;i++){
                if(visited[i]==0) printf("%d ",i);
            }
            printf("\n");
        }
    }

    printf("\n");

    for(int i=0;i<8;i++){
        printf("시작 정점 %d\n",i);

        printf("방문 순서: ");
        int visited[MAX_VERTICES]={0};
        dfs_mat(dcg,i,visited);
        printf("끝\n");
        if(is_connected(dcg,visited)){
            printf("결과: 연결 그래프입니다.\n");
        }
        else{
            printf("결과: 비연결 그래프입니다.\n");
            printf("방문하지 않은 정점: ");
            for(int i=0;i<dcg->n;i++){
                if(visited[i]==0) printf("%d ",i);
            }
            printf("\n");
        }
    }

    free(cg);
    free(dcg);
    return 0;
}