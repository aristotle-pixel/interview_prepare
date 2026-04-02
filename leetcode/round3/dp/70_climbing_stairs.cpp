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

// 题目: 70. climbing stairs
// 函数签名 (C++):
// int climbStairs(int n);
//
// 示例:
// 输入: 5
// 输出: 8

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

int climbStairs(int n) {
    if (n <= 2) return n;
    vector<int> dp(n + 1, 0);
    dp[1] = 1;
    dp[2] = 2;
    for (int i = 3; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}

int main() {
    int n;

    // 测试用例 1
    n = 2;
    cout << "Test Case 1: " << climbStairs(n) << endl;

    // 测试用例 2
    n = 3;
    cout << "Test Case 2: " << climbStairs(n) << endl;

    // 测试用例 3
    n = 5;
    cout << "Test Case 3: " << climbStairs(n) << endl;

    return 0;
}
