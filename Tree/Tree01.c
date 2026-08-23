//순회 프로그램

#include <stdio.h>
#include <stdlib.h>

//링크 표현법
typedef struct TreeNode{
    int data;
    struct TreeNode *left,*right;
}TreeNode;

/*
 이진 트리의 성질
 : 노드의 개수=n => 간선의 개수 n-1;
   높이가 h => h~2^h-1개의 노드를 가진다.
   노드가 n => [log(n+1)]~n 높이를 가진다.

 이진 트리의 표현법
 : 배열:
    노드 i의 부모 인덱스=i/2;
    노드 i의 왼쪽 자식 인덱스=2i;
    노드 i의 오른쪽 자식 인덱스=2i+1;
    인덱스 0은 사용되지 않음

   링크:
    노드=구조체;
    구조체=data+leftlink+rightlink;
*/



TreeNode n1={1, NULL, NULL};
TreeNode n2={4, &n1, NULL};
TreeNode n3={16, NULL, NULL};
TreeNode n4={25, NULL, NULL};
TreeNode n5={20, &n3, &n4};
TreeNode n6={15, &n2, &n5};
TreeNode *root= &n6;

//중위 순회(root가 중간)
void inorder(TreeNode* root){
    if(root){
        inorder(root->left);
        printf("[%d]",root->data);
        inorder(root->right);
    }
}
//전위 순회(root가 처음)
void preorder(TreeNode* root){
    if(root){
        printf("[%d]",root->data);
        preorder(root->left);
        preorder(root->right);
    }
}
//후위 순회(root가 나중)
void postorder(TreeNode* root){
    if(root){
        postorder(root->left);
        postorder(root->right);
        printf("[%d]",root->data);
    }
}

//recursionX, 반복 순회
#define SIZE 100
int top=-1;
TreeNode* stack[SIZE];

void push(TreeNode* p){
    if(top<SIZE-1){
        stack[++top]=p;
    }
}

TreeNode* pop(){
    TreeNode* p=NULL;
    if(top>=0){
        p=stack[top--];
    }
    return p;
}

//반복 중위 순회 (이거만 수업에서 다룸)
void inorder_iter(TreeNode* root){
    while(1){
        for(;root;root=root->left){
            push(root);
        }
        root=pop();
        if(!root) break;
        printf("[%d]",root->data);
        root=root->right;
    }
}
//반복 전위 순회
void preorder_iter(TreeNode *root)
{
    if (root == NULL) return;

    push(root);

    while (top != -1) {
        TreeNode *node = pop();

        printf("[%d]", node->data);

        if (node->right)
            push(node->right);
        if (node->left)
            push(node->left);
    }
}

//반복 후위 순회
TreeNode *stack1[SIZE];
TreeNode *stack2[SIZE];
int top1 = -1;
int top2 = -1;

void push1(TreeNode *p) {
    if (top1 < SIZE - 1)
        stack1[++top1] = p;
}
TreeNode *pop1() {
    if (top1 >= 0)
        return stack1[top1--];
    return NULL;
}

void push2(TreeNode *p) {
    if (top2 < SIZE - 1)
        stack2[++top2] = p;
}
TreeNode *pop2() {
    if (top2 >= 0)
        return stack2[top2--];
    return NULL;
}

void postorder_iter(TreeNode *root)
{
    if (root == NULL) return;

    push1(root);

    while (top1 != -1) {
        TreeNode *node = pop1();
        push2(node);

        if (node->left)
            push1(node->left);
        if (node->right)
            push1(node->right);
    }

    while (top2 != -1) {
        TreeNode *node = pop2();
        printf("[%d]", node->data);
    }
}

int main(){
    printf("중위 순회=");
    inorder(root);
    printf("\n");
    printf("전위 순회=");
    preorder(root);
    printf("\n");
    printf("후위 순회=");
    postorder(root);
    printf("\n");

    printf("반복 중위 순회=");
    inorder_iter(root);
    printf("\n");
    printf("반복 전위 순회=");
    preorder_iter(root);
    printf("\n");
    printf("반복 후위 순회=");
    postorder_iter(root);
    printf("\n");
}