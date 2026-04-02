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

// 题目: 62. unique paths
// 函数签名 (C++):
// int uniquePaths(int m, int n);
//
// 示例:
// 输入: m=3, n=7
// 输出: 28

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

int uniquePaths(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        }
    }
    return dp[m - 1][n - 1];
}

int main() {
    int m, n;

    // 测试用例 1
    m = 3, n = 7;
    cout << "Test Case 1: " << uniquePaths(m, n) << endl;

    // 测试用例 2
    m = 3, n = 2;
    cout << "Test Case 2: " << uniquePaths(m, n) << endl;

    // 测试用例 3
    m = 7, n = 3;
    cout << "Test Case 3: " << uniquePaths(m, n) << endl;

    return 0;
}
