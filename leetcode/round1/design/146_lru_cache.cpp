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

// 题目: 146. lru cache
// 函数签名 (C++):
// // class LRUCache {
// public:
//     LRUCache(int capacity);
//     int get(int key);
//     void put(int key, int value);
// };
//
// 示例:
// 输入: capacity=2, put(1,1), put(2,2), get(1)=1, put(3,3), get(2)=-1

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
