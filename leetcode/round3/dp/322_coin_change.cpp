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

// 题目: 322. coin change
// 函数签名 (C++):
// int coinChange(vector<int>& coins, int amount);
//
// 示例:
// 输入: coins=[1,5,11], amount=11
// 输出: 1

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

int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);
    dp[0] = 0;
    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (i - coin >= 0) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }
    return dp[amount] == amount + 1 ? -1 : dp[amount];
}

int main() {
    vector<int> coins;
    int amount;

    // 测试用例 1
    coins = {1, 2, 5}, amount = 11;
    cout << "Test Case 1: " << coinChange(coins, amount) << endl;

    // 测试用例 2
    coins = {2}, amount = 3;
    cout << "Test Case 2: " << coinChange(coins, amount) << endl;

    // 测试用例 3
    coins = {1}, amount = 0;
    cout << "Test Case 3: " << coinChange(coins, amount) << endl;

    return 0;
}
