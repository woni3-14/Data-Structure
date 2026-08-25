#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define SWAP(x,y,t) ((t)=(x), (x)=(y), (y)=(t))

typedef struct {
char name[20];
int id;
int score;
} Student;

void insertion_sort(Student list[],int n){
    int key,j;
    Student tmp;
    for(int i=0;i<n;i++){
        key=list[i].id;
        tmp=list[i];
        for(j=i-1;j>=0&&list[j].id>key;j--){
            list[j+1]=list[j]; // 레코드의 오른쪽 이동
        }
        list[j+1]=tmp;
    }
} 

void insertion_sort_d(Student list[],int n){
    int key,j;
    Student tmp;
    for(int i=0;i<n;i++){
        key=list[i].score;
        tmp=list[i];
        for(j=i-1;j>=0&&list[j].score<key;j--){
            list[j+1]=list[j]; // 레코드의 오른쪽 이동
        }
        list[j+1]=tmp;
    }
}

int main(){
    int n=MAX_SIZE;
    Student students[] = { 
{"Kim",   2023005, 85}, 
{"Lee",   2023002, 90}, 
{"Park",  2023004, 85}, 
{"Choi",  2023001, 95}, 
{"Jung",  2023003, 90},
{"Kang",  2023010, 78},
{"Yoon",  2023007, 88},
{"Han",   2023006, 95}, 
{"Oh",    2023009, 70}, 
{"Shin",  2023008, 88} };
    printf("[원본 데이터]\n");
    for(int i=0;i<10;i++)
        printf("%s %d %d\n",students[i].name,students[i].id,students[i].score);
    printf("학번 기준 오름차순 정렬\n");
    insertion_sort(students,10);
    for(int i=0;i<10;i++)
        printf("%s %d %d\n",students[i].name,students[i].id,students[i].score);
    printf("점수 기준 내림차순 정렬\n");
    insertion_sort_d(students,10);
    for(int i=0;i<10;i++)
        printf("%s %d %d\n",students[i].name,students[i].id,students[i].score);
    puts("");
    return 0;
}