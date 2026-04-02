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

// 题目: 15. three sum
// 函数签名 (C++):
// vector<vector<int>> threeSum(vector<int>& nums);
//
// 示例:
// 输入: [-1,0,1,2,-1,-4]
// 输出: [[-1,-1,2],[-1,0,1]]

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

vector<vector<int>> threeSum(vector<int>& nums) {
    vector<vector<int>> res;
    sort(nums.begin(), nums.end());
    for (int i = 0; i < (int)nums.size() - 2; i++) {
        if (i > 0 && nums[i] == nums[i-1]) continue;  // 跳过重复
        int l = i + 1, r = nums.size() - 1;
        while (l < r) {
            int sum = nums[i] + nums[l] + nums[r];
            if (sum == 0) {
                res.push_back({nums[i], nums[l], nums[r]});
                while (l < r && nums[l] == nums[l+1]) l++;  // 跳过重复
                while (l < r && nums[r] == nums[r-1]) r--;
                l++; r--;
            } else if (sum < 0) l++;
            else r--;
        }
    }
    return res;
}

int main() {
    vector<int> a = {-1,0,1,2,-1,-4};
    auto r1 = threeSum(a);
    cout << "期望 [-1,-1,2],[-1,0,1]:" << endl;
    for (auto& v : r1) cout << "[" << v[0] << "," << v[1] << "," << v[2] << "] ";
    cout << endl;

    vector<int> b = {0,0,0};
    auto r2 = threeSum(b);
    cout << "期望 [0,0,0]: ";
    for (auto& v : r2) cout << "[" << v[0] << "," << v[1] << "," << v[2] << "] ";
    cout << endl;
    return 0;
}
