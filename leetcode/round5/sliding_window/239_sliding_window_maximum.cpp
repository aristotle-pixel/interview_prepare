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

// 题目: 239. sliding window maximum
// 函数签名 (C++):
// vector<int> maxSlidingWindow(vector<int>& nums, int k);
//
// 示例:
// 输入: nums=[1,3,-1,-3,5,3,6,7], k=3
// 输出: [3,3,5,5,6,7]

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
