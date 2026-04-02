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

// 题目: 152. maximum product subarray
// 函数签名 (C++):
// int maxProduct(vector<int>& nums);
//
// 示例:
// 输入: [2,3,-2,4]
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

int maxProduct(vector<int>& nums) {
    int maxProd = nums[0], minProd = nums[0], result = nums[0];
    for (int i = 1; i < nums.size(); i++) {
        if (nums[i] < 0) swap(maxProd, minProd);
        maxProd = max(nums[i], maxProd * nums[i]);
        minProd = min(nums[i], minProd * nums[i]);
        result = max(result, maxProd);
    }
    return result;
}

int main() {
    vector<int> nums;

    // 测试用例 1
    nums = {2, 3, -2, 4};
    cout << "Test Case 1: " << maxProduct(nums) << endl;

    // 测试用例 2
    nums = {-2, 0, -1};
    cout << "Test Case 2: " << maxProduct(nums) << endl;

    // 测试用例 3
    nums = {0, 2};
    cout << "Test Case 3: " << maxProduct(nums) << endl;

    return 0;
}
