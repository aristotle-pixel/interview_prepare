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

// 题目: 283. move zeroes
// 函数签名 (C++):
// void moveZeroes(vector<int>& nums);
//
// 示例:
// 输入: [0,1,0,3,12]
// 输出: [1,3,12,0,0]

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
