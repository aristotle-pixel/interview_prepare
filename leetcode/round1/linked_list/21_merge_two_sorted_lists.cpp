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

// 题目: 21. merge two sorted lists
// 函数签名 (C++):
// ListNode* mergeTwoLists(ListNode* l1, ListNode* l2);
//
// 示例:
// 输入: 1->2->4, 1->3->4
// 输出: 1->1->2->3->4->4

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
