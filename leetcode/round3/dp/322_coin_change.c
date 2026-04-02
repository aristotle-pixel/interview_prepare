#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 322. Coin Change
// 思路: 完全背包 DP，dp[i] 表示凑成金额 i 的最少硬币数
//       dp[i] = min(dp[i - coin] + 1) for each coin <= i
//       初始化 dp[0]=0，其余为 amount+1（表示不可达）

int coinChange(int *coins, int coinsSize, int amount) {
    int INF = amount + 1;
    int *dp = (int *)malloc((amount + 1) * sizeof(int));
    dp[0] = 0;
    for (int i = 1; i <= amount; i++) dp[i] = INF;

    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < coinsSize; j++) {
            if (coins[j] <= i) {
                int candidate = dp[i - coins[j]] + 1;
                if (candidate < dp[i]) dp[i] = candidate;
            }
        }
    }
    int result = dp[amount] > amount ? -1 : dp[amount];
    free(dp);
    return result;
}

int main() {
    // 测试1: coins=[1,2,5], amount=11 -> 3
    {
        int coins[] = {1, 2, 5};
        int result = coinChange(coins, 3, 11);
        printf("Test1: expected=3,  got=%d %s\n", result, result == 3  ? "OK" : "FAIL");
    }
    // 测试2: coins=[2], amount=3 -> -1
    {
        int coins[] = {2};
        int result = coinChange(coins, 1, 3);
        printf("Test2: expected=-1, got=%d %s\n", result, result == -1 ? "OK" : "FAIL");
    }
    // 测试3: coins=[1], amount=0 -> 0
    {
        int coins[] = {1};
        int result = coinChange(coins, 1, 0);
        printf("Test3: expected=0,  got=%d %s\n", result, result == 0  ? "OK" : "FAIL");
    }
    // 测试4: coins=[1,5,10,25], amount=30 -> 2
    {
        int coins[] = {1, 5, 10, 25};
        int result = coinChange(coins, 4, 30);
        printf("Test4: expected=2,  got=%d %s\n", result, result == 2  ? "OK" : "FAIL");
    }
    // 测试5: coins=[2], amount=1 -> -1
    {
        int coins[] = {2};
        int result = coinChange(coins, 1, 1);
        printf("Test5: expected=-1, got=%d %s\n", result, result == -1 ? "OK" : "FAIL");
    }
    return 0;
}
