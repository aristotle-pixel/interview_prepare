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

// 题目: 295. find median from data stream
// 函数签名 (C++):
// // class MedianFinder {
// public:
//     void addNum(int num);
//     double findMedian();
// };
//
// 示例:
// addNum(1), addNum(2), findMedian()=1.5, addNum(3), findMedian()=2.0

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
