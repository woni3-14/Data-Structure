#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int data;
    struct TreeNode *left,*right;
}TreeNode;

// 주어진 value보다 작으면 노드 값 출력
void less_than_value(TreeNode* root,int value){
    if(root){
        less_than_value(root->left,value);
        if(root->data<value) printf("%d보다 작은 노드: [%d]\n",value,root->data);
        less_than_value(root->right,value);
    }
}
void Ex15(TreeNode* root){
    int value;
    printf("값을 입력하시오: ");
    scanf("%d",&value);

    less_than_value(root,value);
}

// 자식이 하나만 있는 노드의 개수 반환
int get_onechild_count(TreeNode *root) {
    int count = 0;
    if (root != NULL) {
        // 자식이 하나인 경우 count를 1로 시작
        if ((root->left == NULL && root->right != NULL) || 
            (root->left != NULL && root->right == NULL)) {
            count = 1; 
        }
        
        // 자식이 하나이든, 둘이든, 없든 하위 노드는 무조건 계속 탐색해서 더해줌
        count += get_onechild_count(root->left) + get_onechild_count(root->right);
    }
    return count;
}

// 자식이 정확히 하나인 노드의 개수를 반환하는 함수
int get_one_child_count(TreeNode *root) {
    // 1. 공백 트리인 경우
    if (root == NULL) {
        return 0;
    }
    
    // 2. 왼쪽 자식만 있거나, 오른쪽 자식만 있는 경우 (자식이 하나인 노드)
    if ((root->left != NULL && root->right == NULL) || 
        (root->left == NULL && root->right != NULL)) {
        return 1 + get_one_child_count(root->left) + get_one_child_count(root->right);
    }
    
    // 3. 자식이 없거나(단말 노드) 2개 모두 있는 경우 (현재 노드는 제외하고 자식 노드들 탐색)
    return get_one_child_count(root->left) + get_one_child_count(root->right);
}



int main(){

    //		  15
    //	   4		 20
    //    1	      16  25
    TreeNode n1={1, NULL, NULL};
TreeNode n2={4, &n1, NULL};
TreeNode n3={16, NULL, NULL};
TreeNode n4={25, NULL, NULL};
TreeNode n5={20, &n3, &n4};
TreeNode n6={15, &n2, &n5};
TreeNode *root= &n6;

    printf("자식이 하나인 노드 개수: %d\n",get_onechild_count(root));
}