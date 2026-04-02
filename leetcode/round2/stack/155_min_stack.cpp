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

// 题目: 155. min stack
// 函数签名 (C++):
// // class MinStack {
// public:
//     void push(int val);
//     void pop();
//     int top();
//     int getMin();
// };
//
// 示例:
// push(-2),push(0),push(-3),getMin()=-3,pop(),top()=0,getMin()=-2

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

class MinStack {
    stack<int> data;
    stack<int> minData;
public:
    void push(int val) {
        data.push(val);
        if (minData.empty() || val <= minData.top())
            minData.push(val);
    }
    void pop() {
        if (data.top() == minData.top()) minData.pop();
        data.pop();
    }
    int top() { return data.top(); }
    int getMin() { return minData.top(); }
};

int main() {
    MinStack s;
    s.push(-2); s.push(0); s.push(-3);
    cout << "期望 -3: " << s.getMin() << endl;
    s.pop();
    cout << "期望 0: " << s.top() << endl;
    cout << "期望 -2: " << s.getMin() << endl;
    return 0;
}
