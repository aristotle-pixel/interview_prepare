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

// 题目: 56. merge intervals
// 函数签名 (C++):
// vector<vector<int>> merge(vector<vector<int>>& intervals);
//
// 示例:
// 输入: [[1,3],[2,6],[8,10],[15,18]]
// 输出: [[1,6],[8,10],[15,18]]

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

vector<vector<int>> merge(vector<vector<int>>& intervals)
{
    vector<vector<int>> ans;
    sort(intervals.begin(), intervals.end());
    for (int i = 0; i < intervals.size(); i++) {
        if (ans.empty() || ans.back()[1] < intervals[i][0]) {
            ans.push_back(intervals[i]);
        } else {
            ans.back()[1] = (intervals[i][1] > ans.back()[1]) ? intervals[i][1] : ans.back()[1];
        }
    }
    return ans;
}

void print(vector<vector<int>>& v) {
    for (auto& i : v) cout << "[" << i[0] << "," << i[1] << "] ";
    cout << endl;
}

int main() {
    vector<vector<int>> a = {{1,3},{2,6},{8,10},{15,18}};
    auto r1 = merge(a); cout << "期望 [1,6][8,10][15,18]: "; print(r1);

    vector<vector<int>> b = {{1,4},{4,5}};
    auto r2 = merge(b); cout << "期望 [1,5]: "; print(r2);

    vector<vector<int>> c = {{1,4},{2,3}};
    auto r3 = merge(c); cout << "期望 [1,4]: "; print(r3);

    vector<vector<int>> d = {{1,2}};
    auto r4 = merge(d); cout << "期望 [1,2]: "; print(r4);

    return 0;
}
