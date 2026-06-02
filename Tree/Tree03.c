#include <stdio.h>
#include <stdlib.h>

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

// 18번: 중위 순회 (오름차순 정렬: L -> Root -> R)
void inorder(TreeNode* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

// 19번: 역순 중위 순회 (내림차순 정렬: R -> Root -> L)
void reverse_inorder(TreeNode* root) {
    if (root != NULL) {
        reverse_inorder(root->right);
        printf("%d ", root->key);
        reverse_inorder(root->left);
    }
}

int main() {
    int arr[] = { 11, 3, 4, 1, 56, 5, 6, 2, 98, 32, 23 };
    int n = sizeof(arr) / sizeof(arr[0]);
    TreeNode* root = NULL;

    // 배열의 요소를 하나씩 트리에 삽입
    for (int i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }

    printf("18번 결과 (오름차순): ");
    inorder(root);
    printf("\n");

    printf("19번 결과 (내림차순): ");
    reverse_inorder(root);
    printf("\n");

    return 0;
}