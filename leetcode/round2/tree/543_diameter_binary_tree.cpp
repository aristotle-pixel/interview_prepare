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

// 题目: 543. diameter binary tree
// 函数签名 (C++):
// int diameterOfBinaryTree(TreeNode* root);
//
// 示例:
// 输入: [1,2,3,4,5]
// 输出: 3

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

int maxDiameter = 0;

int depth(TreeNode* root) {
    if (!root) return 0;
    int l = depth(root->left);
    int r = depth(root->right);
    maxDiameter = max(maxDiameter, l + r);
    return max(l, r) + 1;
}

int diameterOfBinaryTree(TreeNode* root) {
    maxDiameter = 0;
    depth(root);
    return maxDiameter;
}

int main() {
    TreeNode* r = new TreeNode(1);
    r->left = new TreeNode(2); r->right = new TreeNode(3);
    r->left->left = new TreeNode(4); r->left->right = new TreeNode(5);
    cout << "期望 3: " << diameterOfBinaryTree(r) << endl;

    TreeNode* r2 = new TreeNode(1);
    r2->left = new TreeNode(2);
    cout << "期望 1: " << diameterOfBinaryTree(r2) << endl;
    return 0;
}
