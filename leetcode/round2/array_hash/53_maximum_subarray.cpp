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

// 题目: 53. maximum subarray
// 函数签名 (C++):
// int maxSubArray(vector<int>& nums);
//
// 示例:
// 输入: [-2,1,-3,4,-1,2,1,-5,4]
// 输出: 6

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

int maxSubArray(vector<int>& nums)
{
    int cur_sum = 0;
    int res_max = -INT_MAX;
    for (int i = 0; i < nums.size(); i++) {
        cur_sum = max(nums[i], cur_sum + nums[i]);
        res_max = max(cur_sum, res_max);
    }
    return res_max;
}

int main() {
    vector<int> a = {-2,1,-3,4,-1,2,1,-5,4};
    cout << "期望 6: " << maxSubArray(a) << endl;

    vector<int> b = {1};
    cout << "期望 1: " << maxSubArray(b) << endl;

    vector<int> c = {5,4,-1,7,8};
    cout << "期望 23: " << maxSubArray(c) << endl;

    vector<int> d = {-1,-2,-3};
    cout << "期望 -1: " << maxSubArray(d) << endl;

    return 0;
}
