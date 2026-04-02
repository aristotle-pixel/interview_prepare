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

// 题目: 226. invert binary tree
// 函数签名 (C++):
// TreeNode* invertTree(TreeNode* root);
//
// 示例:
// 输入: [4,2,7,1,3,6,9]
// 输出: [4,7,2,9,6,3,1]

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
TreeNode* invertTree(TreeNode* root) {
    if (!root) return nullptr;
    swap(root->left, root->right);
    invertTree(root->left);
    invertTree(root->right);
    return root;
}

void print(TreeNode* root) {
    if (!root) return;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* node = q.front(); q.pop();
        cout << node->val << " ";
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
    cout << endl;
}

int main() {
    TreeNode* r = new TreeNode(4);
    r->left = new TreeNode(2); r->right = new TreeNode(7);
    r->left->left = new TreeNode(1); r->left->right = new TreeNode(3);
    r->right->left = new TreeNode(6); r->right->right = new TreeNode(9);
    cout << "期望 4 7 2 9 6 3 1: "; print(invertTree(r));
    return 0;
}
