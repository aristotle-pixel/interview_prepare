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

// 题目: 11. container with most water
// 函数签名 (C++):
// int maxArea(vector<int>& height);
//
// 示例:
// 输入: [1,8,6,2,5,4,8,3,7]
// 输出: 49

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

int maxArea(vector<int>& height)
{
    int n = height.size();
    int l = 0, r = n - 1;
    int max_area = 0;
    while (l < r) {
        int area = min(height[l], height[r]) * (r - l);
        max_area = max(area, max_area);
        if (height[l] < height[r]) {
            l++;
        } else {
            r--;
        }
    }
    return max_area;
}

int main() {
    vector<int> a = {1,8,6,2,5,4,8,3,7};
    cout << "期望 49: " << maxArea(a) << endl;

    vector<int> b = {1,1};
    cout << "期望 1: " << maxArea(b) << endl;

    vector<int> c = {4,3,2,1,4};
    cout << "期望 16: " << maxArea(c) << endl;

    vector<int> d = {1,2,1};
    cout << "期望 2: " << maxArea(d) << endl;

    return 0;
}
