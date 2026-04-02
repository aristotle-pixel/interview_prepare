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

// 题目: 236. lowest common ancestor
// 函数签名 (C++):
// TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q);
//
// 示例:
// 输入: root=[3,5,1], p=5, q=1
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

// TODO: 在这里实现

int main() {
    // TODO: 添加测试用例
    return 0;
}
