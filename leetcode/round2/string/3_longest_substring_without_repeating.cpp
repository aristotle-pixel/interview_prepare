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

// 题目: 3. longest substring without repeating
// 函数签名 (C++):
// int lengthOfLongestSubstring(string s);
//
// 示例:
// 输入: "abcabcbb"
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

// TODO: 在这里实现
int lengthOfLongestSubstring(string s)
{
    int alpha[128] = {0};
    int l = 0;
    int res = 0;
    for (int r = 0; r < s.size(); r++) {
        alpha[s[r]]++;
        while (alpha[s[r]] > 1) {
            alpha[s[l++]]--;
        }
        res = max(res, r - l + 1);
    }
    return res;
}

int main() {
    cout << "期望 3: " << lengthOfLongestSubstring("abcabcbb") << endl;
    cout << "期望 1: " << lengthOfLongestSubstring("bbbbb") << endl;
    cout << "期望 3: " << lengthOfLongestSubstring("pwwkew") << endl;
    cout << "期望 0: " << lengthOfLongestSubstring("") << endl;
    cout << "期望 2: " << lengthOfLongestSubstring("au") << endl;
    return 0;
}
