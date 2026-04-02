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

// 题目: 46. permutations
// 函数签名 (C++):
// vector<vector<int>> permute(vector<int>& nums);
//
// 示例:
// 输入: [1,2,3]
// 输出: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]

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

void backtrack(vector<int>& nums, vector<vector<int>>& result, vector<int>& path, vector<bool>& used) {
    if (path.size() == nums.size()) {
        result.push_back(path);
        return;
    }
    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;
        path.push_back(nums[i]);
        used[i] = true;
        backtrack(nums, result, path, used);
        path.pop_back();
        used[i] = false;
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> path;
    vector<bool> used(nums.size(), false);
    backtrack(nums, result, path, used);
    return result;
    
}

int main() {
    // TODO: 添加测试用例
    vector<int> nums;
    vector<vector<int>> result;

    // 测试用例 1
    nums = {1, 2, 3};
    result = permute(nums);
    cout << "Test Case 1: \n";
    for (const auto& perm : result) {
        for (int num : perm) {
            cout << num << " ";
        }
        cout << endl;
    }

    // 测试用例 2
    nums = {0, 1};
    result = permute(nums);
    cout << "Test Case 2: \n";
    for (const auto& perm : result) {
        for (int num : perm) {
            cout << num << " ";
        }
        cout << endl;
    }

    // 测试用例 3
    nums = {1};
    result = permute(nums);
    cout << "Test Case 3: \n";
    for (const auto& perm : result) {
        for (int num : perm) {
            cout << num << " ";
        }
        cout << endl;
    }

    // 测试用例 4
    nums = {};
    result = permute(nums);
    cout << "Test Case 4: \n";
    for (const auto& perm : result) {
        for (int num : perm) {
            cout << num << " ";
        }
        cout << endl;
    }

    return 0;
}
