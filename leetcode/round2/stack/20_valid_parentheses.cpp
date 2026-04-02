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

// 题目: 20. valid parentheses
// 函数签名 (C++):
// bool isValid(string s);
//
// 示例:
// 输入: "()[]{}"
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

// TODO: 在这里实现
bool isValid(string s)
{
    stack<char> sk;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '(') {sk.push(')');}
        else if (s[i] == '[') {sk.push(']');}
        else if (s[i] == '{') {sk.push('}');}
        else {
            if (sk.empty() || sk.top() != s[i]) return false;
                sk.pop();
        }
    }
    return sk.empty();
}

int main() {
    cout << "期望 1: " << isValid("()[]{}") << endl;
    cout << "期望 1: " << isValid("()") << endl;
    cout << "期望 0: " << isValid("(]") << endl;
    cout << "期望 0: " << isValid("([)]") << endl;
    cout << "期望 1: " << isValid("{[]}") << endl;
    cout << "期望 0: " << isValid("]") << endl;
    return 0;
}
