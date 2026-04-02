#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
using namespace std;

// 题目: 101. symmetric tree
// 函数签名 (C++):
// bool isSymmetric(TreeNode* root);
//
// 示例:
// 输入: [1,2,2,3,4,4,3]
// 输出: true

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// TODO: 在这里实现
bool isSymmetricLeftRight(TreeNode *t1, TreeNode *t2)
{
    if (!t1 && !t2) return true;
    if (!t1 || !t2) return false;
    return (t1->val == t2->val) && isSymmetricLeftRight(t1->left, t2->right) &&
            isSymmetricLeftRight(t2->left, t1->right);
}

bool isSymmetric(TreeNode* root)
{
    if (!root) return true;
    return isSymmetricLeftRight(root->left, root->right);
}
int main() {
    // 对称树 [1,2,2,3,4,4,3]
    TreeNode *r1 = new TreeNode(1);
    r1->left = new TreeNode(2); r1->right = new TreeNode(2);
    r1->left->left = new TreeNode(3); r1->left->right = new TreeNode(4);
    r1->right->left = new TreeNode(4); r1->right->right = new TreeNode(3);
    cout << "期望 1: " << isSymmetric(r1) << endl;

    // 非对称树 [1,2,2,null,3,null,3]
    TreeNode *r2 = new TreeNode(1);
    r2->left = new TreeNode(2); r2->right = new TreeNode(2);
    r2->left->right = new TreeNode(3); r2->right->right = new TreeNode(3);
    cout << "期望 0: " << isSymmetric(r2) << endl;

    // 单节点
    cout << "期望 1: " << isSymmetric(new TreeNode(1)) << endl;

    return 0;
}
