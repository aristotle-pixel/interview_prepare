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

// 题目: 1. two sum
// 函数签名 (C++):
// vector<int> twoSum(vector<int>& nums, int target);
//
// 示例:
// 输入: nums=[2,7,11,15], target=9
// 输出: [0,1]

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
vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> mp;
    for (int i = 0; i < nums.size(); i++) {
        if (mp.count(target - nums[i])) {
            return {mp[target - nums[i]], i};
        } else {
            mp[nums[i]] = i;
        }
    }
    return {};
}

int main() {
    vector<int> a = {2,7,11,15};
    auto r1 = twoSum(a, 9);
    cout << "期望 [0,1]: [" << r1[0] << "," << r1[1] << "]" << endl;

    vector<int> b = {0,4,3,0};
    auto r2 = twoSum(b, 0);
    cout << "期望 [0,3]: [" << r2[0] << "," << r2[1] << "]" << endl;

    vector<int> c = {-3,4,3,90};
    auto r3 = twoSum(c, 0);
    cout << "期望 [0,2]: [" << r3[0] << "," << r3[1] << "]" << endl;

    vector<int> d = {3,3};
    auto r4 = twoSum(d, 6);
    cout << "期望 [0,1]: [" << r4[0] << "," << r4[1] << "]" << endl;

    return 0;
}
