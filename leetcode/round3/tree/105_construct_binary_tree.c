#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 105. Construct Binary Tree from Preorder and Inorder Traversal
// 思路: 递归建树
//   - 前序遍历第一个元素是根节点
//   - 在中序遍历中找到根节点的位置 pos，其左侧为左子树，右侧为右子树
//   - 左子树节点数 leftSize = pos - inStart
//   - 递归构建左子树和右子树

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int val) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->val  = val;
    node->left = node->right = NULL;
    return node;
}

// 在 inorder[inStart..inEnd] 中找 val 的位置
int findIndex(int* inorder, int inStart, int inEnd, int val) {
    for (int i = inStart; i <= inEnd; i++) {
        if (inorder[i] == val) return i;
    }
    return -1;
}

TreeNode* buildHelper(int* preorder, int preStart, int preEnd,
                      int* inorder,  int inStart,  int inEnd) {
    if (preStart > preEnd) return NULL;

    // 当前子树的根
    int rootVal = preorder[preStart];
    TreeNode* root = newNode(rootVal);

    // 在中序中找根的位置
    int pos = findIndex(inorder, inStart, inEnd, rootVal);
    int leftSize = pos - inStart;

    // 递归构建左子树
    root->left = buildHelper(preorder, preStart + 1, preStart + leftSize,
                             inorder,  inStart,       pos - 1);
    // 递归构建右子树
    root->right = buildHelper(preorder, preStart + leftSize + 1, preEnd,
                              inorder,  pos + 1,                 inEnd);
    return root;
}

TreeNode* buildTree(int* preorder, int preorderSize,
                    int* inorder,  int inorderSize) {
    return buildHelper(preorder, 0, preorderSize - 1,
                       inorder,  0, inorderSize  - 1);
}

// 辅助：层序遍历打印树（用 NULL 节点打印 "null"）
void printLevelOrder(TreeNode* root) {
    if (!root) { printf("[]\n"); return; }
    // 简单队列
    TreeNode** queue = (TreeNode**)malloc(10000 * sizeof(TreeNode*));
    int head = 0, tail = 0;
    queue[tail++] = root;
    printf("[");
    bool first = true;
    while (head < tail) {
        TreeNode* node = queue[head++];
        if (!first) printf(",");
        first = false;
        if (node) {
            printf("%d", node->val);
            queue[tail++] = node->left;
            queue[tail++] = node->right;
        } else {
            printf("null");
        }
    }
    printf("]\n");
    free(queue);
}

// 辅助：释放树
void freeTree(TreeNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    // 测试用例 1: preorder=[3,9,20,15,7], inorder=[9,3,15,20,7]
    // 期望: [3,9,20,null,null,15,7]
    int pre1[] = {3, 9, 20, 15, 7};
    int in1[]  = {9, 3, 15, 20, 7};
    TreeNode* t1 = buildTree(pre1, 5, in1, 5);
    printf("Test 1: ");
    printLevelOrder(t1);
    printf("        expected: [3,9,20,null,null,15,7]\n");
    freeTree(t1);

    // 测试用例 2: preorder=[-1], inorder=[-1]
    // 期望: [-1]
    int pre2[] = {-1};
    int in2[]  = {-1};
    TreeNode* t2 = buildTree(pre2, 1, in2, 1);
    printf("Test 2: ");
    printLevelOrder(t2);
    printf("        expected: [-1]\n");
    freeTree(t2);

    // 测试用例 3: preorder=[1,2,3], inorder=[2,1,3]
    // 期望: [1,2,3]
    int pre3[] = {1, 2, 3};
    int in3[]  = {2, 1, 3};
    TreeNode* t3 = buildTree(pre3, 3, in3, 3);
    printf("Test 3: ");
    printLevelOrder(t3);
    printf("        expected: [1,2,3]\n");
    freeTree(t3);

    // 测试用例 4: preorder=[1,2,4,5,3], inorder=[4,2,5,1,3]
    // 期望: [1,2,3,4,5]
    int pre4[] = {1, 2, 4, 5, 3};
    int in4[]  = {4, 2, 5, 1, 3};
    TreeNode* t4 = buildTree(pre4, 5, in4, 5);
    printf("Test 4: ");
    printLevelOrder(t4);
    printf("        expected: [1,2,3,4,5]\n");
    freeTree(t4);

    return 0;
}
