#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
#include <numeric>
using namespace std;

// 题目: 416. partition equal subset sum
// 函数签名 (C++):
// bool canPartition(vector<int>& nums);
//
// 示例:
// 输入: [1,5,11,5]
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

bool canPartition(vector<int>& nums) {
    int sum = accumulate(nums.begin(), nums.end(), 0);
    if (sum % 2 != 0) return false;
    int target = sum / 2;
    vector<bool> dp(target + 1, false);
    dp[0] = true;
    for (int num : nums) {
        for (int j = target; j >= num; j--) {
            dp[j] = dp[j] || dp[j - num];
        }
    }
    return dp[target];
}

int main() {
    vector<int> nums;

    // 测试用例 1
    nums = {1, 5, 11, 5};
    cout << "Test Case 1: " << (canPartition(nums) ? "true" : "false") << endl;

    // 测试用例 2
    nums = {1, 2, 3, 5};
    cout << "Test Case 2: " << (canPartition(nums) ? "true" : "false") << endl;

    // 测试用例 3
    nums = {2, 2, 3, 5};
    cout << "Test Case 3: " << (canPartition(nums) ? "true" : "false") << endl;

    return 0;
}
