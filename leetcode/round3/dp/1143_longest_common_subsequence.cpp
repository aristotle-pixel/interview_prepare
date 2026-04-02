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

// 题目: 1143. longest common subsequence
// 函数签名 (C++):
// int longestCommonSubsequence(string text1, string text2);
//
// 示例:
// 输入: text1="abcde", text2="ace"
// 输出: 3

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

int longestCommonSubsequence(string text1, string text2) {
    int m = text1.size(), n = text2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[m][n];
}

int main() {
    string text1, text2;

    // 测试用例 1
    text1 = "abcde", text2 = "ace";
    cout << "Test Case 1: " << longestCommonSubsequence(text1, text2) << endl;

    // 测试用例 2
    text1 = "abc", text2 = "abc";
    cout << "Test Case 2: " << longestCommonSubsequence(text1, text2) << endl;

    // 测试用例 3
    text1 = "abc", text2 = "def";
    cout << "Test Case 3: " << longestCommonSubsequence(text1, text2) << endl;

    return 0;
}
