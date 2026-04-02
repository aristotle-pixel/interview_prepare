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

// 题目: 160. intersection linked lists
// 函数签名 (C++):
// ListNode* getIntersectionNode(ListNode* headA, ListNode* headB);
//
// 示例:
// 输入: A=4->1->8->4->5, B=5->6->1->8->4->5
// 输出: 节点8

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
ListNode* getIntersectionNode(ListNode* headA, ListNode* headB)
{
    ListNode *pA = headA;
    ListNode *pB = headB;

    while (pA != pB) {
        pA = (pA) ? pA->next : headB;
        pB = (pB) ? pB->next : headA;
    }

    return pA;
}

int main() {
    // 构造相交链表: A=4->1->8->4->5, B=5->6->1->8->4->5, 交点=8
    ListNode *common = new ListNode(8);
    common->next = new ListNode(4);
    common->next->next = new ListNode(5);

    ListNode *headA = new ListNode(4);
    headA->next = new ListNode(1);
    headA->next->next = common;

    ListNode *headB = new ListNode(5);
    headB->next = new ListNode(6);
    headB->next->next = new ListNode(1);
    headB->next->next->next = common;

    ListNode *res = getIntersectionNode(headA, headB);
    cout << "期望 8: " << (res ? res->val : -1) << endl;

    // 无交点
    ListNode *a = new ListNode(1);
    ListNode *b = new ListNode(2);
    res = getIntersectionNode(a, b);
    cout << "期望 -1: " << (res ? res->val : -1) << endl;

    return 0;
}
