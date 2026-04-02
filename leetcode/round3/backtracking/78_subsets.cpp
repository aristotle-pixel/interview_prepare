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

// 题目: 78. subsets
// 函数签名 (C++):
// vector<vector<int>> subsets(vector<int>& nums);
//
// 示例:
// 输入: [1,2,3]
// 输出: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]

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

void backtrack(vector<int>& nums, vector<vector<int>>& result, vector<int>& path, int start) {
    result.push_back(path);
    for (int i = start; i < nums.size(); i++) {
        path.push_back(nums[i]);
        backtrack(nums, result, path, i + 1);
        path.pop_back();
    }
}

vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> path;
    backtrack(nums, result, path, 0);
    return result;
}

int main() {
    vector<int> nums;
    vector<vector<int>> result;

    // 测试用例 1
    nums = {1, 2, 3};
    result = subsets(nums);
    cout << "Test Case 1: \n";
    for (const auto& subset : result) {
        cout << "[ ";
        for (int num : subset) {
            cout << num << " ";
        }
        cout << "]\n";
    }

    // 测试用例 2
    nums = {0};
    result = subsets(nums);
    cout << "Test Case 2: \n";
    for (const auto& subset : result) {
        cout << "[ ";
        for (int num : subset) {
            cout << num << " ";
        }
        cout << "]\n";
    }

    // 测试用例 3
    nums = {};
    result = subsets(nums);
    cout << "Test Case 3: \n";
    for (const auto& subset : result) {
        cout << "[ ";
        for (int num : subset) {
            cout << num << " ";
        }
        cout << "]\n";
    }

    return 0;
}
