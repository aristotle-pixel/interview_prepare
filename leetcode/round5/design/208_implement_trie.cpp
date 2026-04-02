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

// 题目: 208. implement trie
// 函数签名 (C++):
// // class Trie {
// public:
//     void insert(string word);
//     bool search(string word);
//     bool startsWith(string prefix);
// };
//
// 示例:
// insert("apple"), search("apple")=true, search("app")=false, startsWith("app")=true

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
