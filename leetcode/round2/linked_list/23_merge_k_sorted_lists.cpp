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

// 题目: 23. merge k sorted lists
// 函数签名 (C++):
// ListNode* mergeKLists(vector<ListNode*>& lists);
//
// 示例:
// 输入: [[1,4,5],[1,3,4],[2,6]]
// 输出: 1->1->2->3->4->4->5->6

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

ListNode* mergeKLists(vector<ListNode*>& lists)
{
    int n = lists.size();
    auto cmp = [](ListNode* a, ListNode* b) { 
        return a->val > b->val;  // 大的优先级低 → 最小堆
    };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);

    for (int i = 0; i < n; i++) {
        ListNode *tmp = lists[i];
        while (tmp) {
            pq.push(tmp);
            tmp = tmp->next;
        }
    }

    ListNode *dummy = new ListNode(0);
    ListNode *cur = dummy;
    while (!pq.empty()) {
        struct ListNode *tmp_node = pq.top();
        pq.pop();
        cur->next = tmp_node;
        cur = cur->next;
    }
    
    cur->next = nullptr;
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
    vector<ListNode*> l1 = {makeList({1,4,5}), makeList({1,3,4}), makeList({2,6})};
    cout << "期望 1 1 2 3 4 4 5 6: "; print(mergeKLists(l1));

    // 空列表
    vector<ListNode*> l2 = {};
    cout << "期望 (空): "; print(mergeKLists(l2));

    // 单个链表
    vector<ListNode*> l3 = {makeList({1,2,3})};
    cout << "期望 1 2 3: "; print(mergeKLists(l3));

    // 含空链表
    vector<ListNode*> l4 = {makeList({1}), nullptr, makeList({2})};
    cout << "期望 1 2: "; print(mergeKLists(l4));

    return 0;
}
