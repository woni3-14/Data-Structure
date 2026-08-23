#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// 트리 노드 구조체 정의
typedef struct TreeNode {
    int key;
    struct TreeNode *left, *right;
} TreeNode;

// 새로운 노드 생성 함수
TreeNode* newNode(int item) {
    TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
    temp->key = item;
    temp->left = temp->right = NULL;
    return temp;
}

// 이진 탐색 트리에 노드 삽입 함수
TreeNode* insert(TreeNode* node, int key) {
    // 트리가 비어있으면 새로운 노드 반환
    if (node == NULL) return newNode(key);

    // 그렇지 않으면 트리를 내려가며 위치 탐색
    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);

    return node;
}

void inorder(TreeNode* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

TreeNode* min_value_node(TreeNode* node){
    TreeNode* currrent=node;
    while(currrent&&currrent->left!=NULL)
        currrent=currrent->left;
    return currrent;
}

TreeNode* delete_node(TreeNode* root, int data) {
    if (root == NULL) return root;

    if (data<(root->key))
        root->left = delete_node(root->left, data);
    else if (data>(root->key))
        root->right = delete_node(root->right, data);
    
    else {
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        } 
        else if (root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }
        // 세 번째 경우
        TreeNode* temp = min_value_node(root->right);

        root->key=temp->key;
        root->right = delete_node(root->right, temp->key);
    }
    return root;
}

int max(int x,int y){
    return (x>y?x:y);
}

int get_height(TreeNode *root)
{
    if(root==NULL) return 0;

    int lh=get_height(root->left);
    int rh=get_height(root->right);

    return 1+(lh>rh? lh:rh);
}

int is_balanced(TreeNode* root){
    if(root==NULL) return 1;

    int lh=get_height(root->left);
    int rh=get_height(root->right);

    if((abs(lh-rh)<=1)&&is_balanced(root->left)&&is_balanced(root->right)) return 1;
    else return 0;
}

int main(){
    TreeNode* root=NULL;
    
    root=insert(root,30);
    root=insert(root,40);
    root=insert(root,10);
    root=insert(root,20);
    root=insert(root,50);
    root=insert(root,60);
    
    printf("이진 탐색 트리 중위 순회 결과:\n");
    inorder(root);
    printf("\n");

    if(is_balanced(root)) printf("[균형 검사] 트리는 균형 잡혀 있습니다.\n");
    else printf("[균형 검사] 트리는 불균형입니다.\n");

    root=delete_node(root,30);
    printf("노드 30 삭제 후 중위 순회\n");
    inorder(root);
    printf("\n");

    if(is_balanced(root)) printf("[균형 검사] 트리는 균형 잡혀 있습니다.\n");
    else printf("[균형 검사] 트리는 불균형입니다.\n");
}