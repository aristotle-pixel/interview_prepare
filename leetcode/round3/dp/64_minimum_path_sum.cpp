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

// 题目: 64. minimum path sum
// 函数签名 (C++):
// int minPathSum(vector<vector<int>>& grid);
//
// 示例:
// 输入: [[1,3,1],[1,5,1],[4,2,1]]
// 输出: 7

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

int minPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    dp[0][0] = grid[0][0];
    for (int i = 1; i < m; i++) dp[i][0] = dp[i - 1][0] + grid[i][0];
    for (int j = 1; j < n; j++) dp[0][j] = dp[0][j - 1] + grid[0][j];
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
        }
    }
    return dp[m - 1][n - 1];
}

int main() {
    vector<vector<int>> grid;

    // 测试用例 1
    grid = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    cout << "Test Case 1: " << minPathSum(grid) << endl;

    // 测试用例 2
    grid = {{1, 2, 3}, {4, 5, 6}};
    cout << "Test Case 2: " << minPathSum(grid) << endl;

    // 测试用例 3
    grid = {{1}};
    cout << "Test Case 3: " << minPathSum(grid) << endl;

    return 0;
}
