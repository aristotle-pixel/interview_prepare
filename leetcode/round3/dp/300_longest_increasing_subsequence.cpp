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

// 题目: 300. longest increasing subsequence
// 函数签名 (C++):
// int lengthOfLIS(vector<int>& nums);
//
// 示例:
// 输入: [10,9,2,5,3,7,101,18]
// 输出: 4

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

int lengthOfLIS(vector<int>& nums) {
    vector<int> dp(nums.size(), 1);
    int maxLength = 1;
    for (int i = 1; i < nums.size(); i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] > nums[j]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        maxLength = max(maxLength, dp[i]);
    }
    return maxLength;
}

int main() {
    vector<int> nums;

    // 测试用例 1
    nums = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << "Test Case 1: " << lengthOfLIS(nums) << endl;

    // 测试用例 2
    nums = {0, 1, 0, 3, 2, 3};
    cout << "Test Case 2: " << lengthOfLIS(nums) << endl;

    // 测试用例 3
    nums = {7, 7, 7, 7, 7, 7, 7};
    cout << "Test Case 3: " << lengthOfLIS(nums) << endl;

    return 0;
}
