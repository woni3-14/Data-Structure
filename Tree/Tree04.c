#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TreeNode {
    char name[100];
    char phone[100];
    struct TreeNode *left, *right;
} TreeNode;

// 새로운 노드 생성 함수
TreeNode* create_node(char* name, char* phone) {
    TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
    strcpy(temp->name, name);
    strcpy(temp->phone, phone);
    temp->left = temp->right = NULL;
    return temp;
}

TreeNode* insert(TreeNode* node, char* name, char* phone) {
    if (node == NULL) return create_node(name, phone);

    // 이름을 사전순으로 비교하여 왼쪽 또는 오른쪽으로 이동
    if (strcmp(name, node->name) < 0)
        node->left = insert(node->left, name, phone);
    else if (strcmp(name, node->name) > 0)
        node->right = insert(node->right, name, phone);

    return node;
}

TreeNode* search(TreeNode* node, char* name) {
    if (node == NULL || strcmp(node->name, name) == 0)
        return node;

    if (strcmp(name, node->name) < 0)
        return search(node->left, name);
    else
        return search(node->right, name);
}

TreeNode* min_value_node(TreeNode* node){
    TreeNode* currrent=node;
    while(currrent&&currrent->left!=NULL)
        currrent=currrent->left;
    return currrent;
}

TreeNode* delete_node(TreeNode* root, char* name) {
    if (root == NULL) return root;

    // 1. 삭제할 노드 탐색
    int res = strcmp(name, root->name);
    if (res < 0)
        root->left = delete_node(root->left, name);
    else if (res > 0)
        root->right = delete_node(root->right, name);
    
    // 2. 삭제할 노드를 찾은 경우
    else {
        // 경우 1 & 2: 자식이 없거나 하나인 경우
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

        // 경우 3: 자식이 두 개인 경우
        // 오른쪽 서브트리에서 가장 작은 노드(후계자)를 찾음
        TreeNode* temp = min_value_node(root->right);

        // 후계자의 데이터를 현재 노드로 복사
        strcpy(root->name, temp->name);
        strcpy(root->phone, temp->phone);

        // 오른쪽 서브트리에서 복사해온 후계자 노드를 삭제
        root->right = delete_node(root->right, temp->name);
    }
    return root;
}

int main() {
    TreeNode* root = NULL;
    char menu;
    char name[100], phone[100];

    while (1) {
        printf("삽입(i), 탐색(s), 삭제(d): ");
        scanf(" %c", &menu);

        if (menu == 'i') {
            printf("친구의 이름: ");
            scanf("%s", name);
            printf("친구의 전화번호: ");
            scanf("%s", phone);
            root = insert(root, name, phone);
        } 
        else if (menu == 's') {
            printf("친구의 이름: ");
            scanf("%s", name);
            TreeNode* result = search(root, name);
            if (result != NULL)
                printf("%s의 전화번호: %s\n", result->name, result->phone);
            else
                printf("찾는 이름이 없습니다.\n");
        } 
        else if (menu == 'd') {
            printf("친구의 이름: ");
            scanf("%s", name);
            root=delete_node(root, name);
            printf("%s를 삭제했습니다.\n",name);
        }
        else if(menu!='i'&&menu!='s'&&menu!='d') break;
    }
    return 0;
}