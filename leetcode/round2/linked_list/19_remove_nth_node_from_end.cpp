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

// 题目: 19. remove nth node from end
// 函数签名 (C++):
// ListNode* removeNthFromEnd(ListNode* head, int n);
//
// 示例:
// 输入: 1->2->3->4->5, n=2
// 输出: 1->2->3->5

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
ListNode* removeNthFromEnd(ListNode* head, int n)
{
    ListNode *dummy = new ListNode(0);
    dummy->next = head;
    ListNode *slow = dummy;
    ListNode *fast = dummy;
    for (int i = 0; i <= n; i++) {
        fast = fast->next;
    }

    while (fast) {
        slow = slow->next;
        fast = fast->next;
    }
    ListNode *del_node = slow->next;
    slow->next = slow->next->next;
    delete del_node;
    return dummy->next;
}

void print(ListNode* head) {
    while (head) { cout << head->val << " "; head = head->next; }
    cout << endl;
}

ListNode* makeList(vector<int> v) {
    ListNode *dummy = new ListNode(0), *cur = dummy;
    for (int x : v) { cur->next = new ListNode(x); cur = cur->next; }
    return dummy->next;
}

int main() {
    // 普通情况
    print(removeNthFromEnd(makeList({1,2,3,4,5}), 2)); // 期望 1 2 3 5

    // 删除头节点
    print(removeNthFromEnd(makeList({1,2,3,4,5}), 5)); // 期望 2 3 4 5

    // 删除尾节点
    print(removeNthFromEnd(makeList({1,2,3,4,5}), 1)); // 期望 1 2 3 4

    // 只有一个节点
    print(removeNthFromEnd(makeList({1}), 1));          // 期望 (空)

    return 0;
}
