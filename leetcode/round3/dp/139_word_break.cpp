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

// 题目: 139. word break
// 函数签名 (C++):
// bool wordBreak(string s, vector<string>& wordDict);
//
// 示例:
// 输入: s="leetcode", wordDict=["leet","code"]
// 输出: true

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

bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> wordSet(wordDict.begin(), wordDict.end());
    vector<bool> dp(s.size() + 1, false);
    dp[0] = true;
    for (int i = 1; i <= s.size(); i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && wordSet.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[s.size()];
}

int main() {
    string s;
    vector<string> wordDict;

    // 测试用例 1
    s = "leetcode", wordDict = {"leet", "code"};
    cout << "Test Case 1: " << (wordBreak(s, wordDict) ? "true" : "false") << endl;

    // 测试用例 2
    s = "applepenapple", wordDict = {"apple", "pen"};
    cout << "Test Case 2: " << (wordBreak(s, wordDict) ? "true" : "false") << endl;

    // 测试用例 3
    s = "catsandog", wordDict = {"cats", "dog", "sand", "and", "cat"};
    cout << "Test Case 3: " << (wordBreak(s, wordDict) ? "true" : "false") << endl;

    return 0;
}
