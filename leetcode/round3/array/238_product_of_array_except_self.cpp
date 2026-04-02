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

// 题目: 238. product of array except self
// 函数签名 (C++):
// vector<int> productExceptSelf(vector<int>& nums);
//
// 示例:
// 输入: [1,2,3,4]
// 输出: [24,12,8,6]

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
vector<int> productExceptSelf(vector<int>& nums)
{
    int n = nums.size();
    vector<int> res(n, 1);
    for (int i = 1; i < n; i++) {
        res[i] = res[i - 1] * nums[i - 1];
    }
    int right_prod = 1;
    for (int i = n - 2; i >= 0; i--) {
        right_prod *= nums[i + 1];
        res[i] *= right_prod;
    }
    return res;
}

int main() {
    // TODO: 添加测试用例
    vector<int> nums;
    vector<int> result;

    // 测试用例 1
    nums = {1, 2, 3, 4};
    result = productExceptSelf(nums);
    cout << "Test Case 1: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    // 测试用例 2
    nums = {0, 0, 0, 0};
    result = productExceptSelf(nums);
    cout << "Test Case 2: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    // 测试用例 3
    nums = {1, 0, 3, 4};
    result = productExceptSelf(nums);
    cout << "Test Case 3: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    // 测试用例 4
    nums = {2, 3, 4, 5};
    result = productExceptSelf(nums);
    cout << "Test Case 4: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
