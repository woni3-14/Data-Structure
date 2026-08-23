#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int max(int a,int b){
    return (a>b)? a:b;
}

// 이진 트리의 추가 연산

typedef struct TreeNode{
    int data;
    struct TreeNode *left,*right;
}TreeNode;

// 노드의 개수 구하기
int get_node_count(TreeNode *node)
{
	int count = 0;

	if (node != NULL)
		count = 1 + get_node_count(node->left) +
		get_node_count(node->right);

	return count;
}

// 단말 노드 개수 구하기
int get_leaf_count(TreeNode *node)
{
	int count = 0;

	if (node != NULL) {
		if (node->left == NULL && node->right == NULL)
			return 1;
		else
			count = get_leaf_count(node->left) +
			get_leaf_count(node->right);
	}
	return count;
}

// 비단말 노드의 개수를 반환하는 함수
int get_non_leaf_count(TreeNode *root) {
    // 1. 공백 트리인 경우
    if (root == NULL) {
        return 0;
    }
    
    // 2. 단말 노드(자식이 없는 노드)인 경우
    if (root->left == NULL && root->right == NULL) {
        return 0;
    }
    
    // 3. 자식이 하나라도 있는 경우 (비단말 노드이므로 1을 더함)
    return 1 + get_non_leaf_count(root->left) + get_non_leaf_count(root->right);
}

// 높이 구하기
int get_height(TreeNode *node)
{
	int height = 0;

	if (node != NULL)
		height = 1 + max(get_height(node->left),
			get_height(node->right));

	return height;
}

// 균형 트리 판별
int is_balanced(TreeNode* root){
    if(root==NULL) return 1;

    int lh=get_height(root->left);
    int rh=get_height(root->right);

    if((abs(lh-rh)<=1)&&is_balanced(root->left)&&is_balanced(root->right)) return 1;
    else return 0;
}

// 동일 트리 판별(같은 구조, 대응 노드 같은 데이터)
int equal(TreeNode* t1,TreeNode* t2){
    if(t1==NULL||t2==NULL){
        if(t1==NULL&&t2==NULL) return 1;
        else return 0;
    }

    if(t1->data!=t2->data) return 0;
    else{
        if(!equal(t1->left,t2->left)) return 0;
        if(!equal(t1->right,t2->right)) return 0;
    }
    return 1;
}

int equal_ver2(TreeNode *t1, TreeNode *t2) {
    // 1. 둘 다 NULL인 경우 (기본 조건: 끝까지 똑같이 내려온 경우)
    if (t1 == NULL && t2 == NULL) {
        return 1;
    }
    
    // 2. 둘 중 하나만 NULL인 경우 (구조가 다른 경우)
    if (t1 == NULL || t2 == NULL) {
        return 0;
    }
    
    // 3. 현재 노드의 데이터가 같은지 확인하고,
    //    왼쪽 서브 트리와 오른쪽 서브 트리가 각각 모두 같은지 재귀적으로 확인
    return (t1->data == t2->data) && 
           equal(t1->left, t2->left) && 
           equal(t1->right, t2->right);
}

// 노드 값 합 계산
int get_sum(TreeNode *root) {
    // 기본 조건: 노드가 NULL(빈 트리)이면 합은 0입니다.
    if (root == NULL) {
        return 0;
    }
    
    // 현재 노드의 값 + 왼쪽 서브트리의 합 + 오른쪽 서브트리의 합
    return root->data + get_sum(root->left) + get_sum(root->right);
}

int main(){
    TreeNode a1={'4',NULL,NULL};
    TreeNode a2={'5',NULL,NULL};
    TreeNode a3={'2',&a1,&a2};
    TreeNode a4={'3',NULL,NULL};
    TreeNode a5={'1',&a3,&a4};
    TreeNode* t1=&a5;

    TreeNode b1={'4',NULL,NULL};
    TreeNode b2={'5',NULL,NULL};
    TreeNode b3={'2',&b1,&b2};
    TreeNode b4={'3',NULL,NULL};
    TreeNode b5={'1',&b3,&b4};
    /*
    TreeNode b1={'4',NULL,NULL};
    TreeNode b2={'2',NULL,NULL};
    TreeNode b3={'5',NULL,NULL};
    TreeNode b4={'3',&b3,NULL};
    TreeNode b5={'1',&b2,&b4};
    */
    TreeNode* t2=&b5;

    if(equal(t1,t2)) printf("동일 트리입니다.\n");
    else printf("동일 트리가 아닙니다.\n");

    printf("비단말 노드 개수: %d\n",get_non_leaf_count(t1));
}