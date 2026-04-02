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

// 题目: 5. longest palindromic substring
// 函数签名 (C++):
// string longestPalindrome(string s);
//
// 示例:
// 输入: "babad"
// 输出: "bab"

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

string longestPalindrome(string s) {
    int n = s.size();
    if (n == 0) return "";
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int start = 0, maxLength = 1;
    for (int i = 0; i < n; i++) dp[i][i] = true;
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                if (len == 2 || dp[i + 1][j - 1]) {
                    dp[i][j] = true;
                    if (len > maxLength) {
                        start = i;
                        maxLength = len;
                    }
                }
            }
        }
    }
    return s.substr(start, maxLength);
}

int main() {
    string s;

    // 测试用例 1
    s = "babad";
    cout << "Test Case 1: " << longestPalindrome(s) << endl;

    // 测试用例 2
    s = "cbbd";
    cout << "Test Case 2: " << longestPalindrome(s) << endl;

    // 测试用例 3
    s = "a";
    cout << "Test Case 3: " << longestPalindrome(s) << endl;

    return 0;
}
