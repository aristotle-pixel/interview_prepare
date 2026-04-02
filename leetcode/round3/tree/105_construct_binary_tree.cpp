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

// 题目: 105. construct binary tree
// 函数签名 (C++):
// TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder);
//
// 示例:
// 输入: preorder=[3,9,20,15,7], inorder=[9,3,15,20,7]
// 输出: [3,9,20,null,null,15,7]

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

int main() {
    // TODO: 添加测试用例
    return 0;
}
