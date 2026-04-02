#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 70. Climbing Stairs
// 思路: 经典 DP，每次可以爬1或2阶，dp[i] = dp[i-1] + dp[i-2]，本质是斐波那契数列
//       用滚动变量替代数组，O(n) 时间，O(1) 空间

int climbStairs(int n) {
    if (n <= 2) return n;
    int prev2 = 1, prev1 = 2;
    for (int i = 3; i <= n; i++) {
        int cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    int tests[]    = {1, 2, 3, 4, 5, 10};
    int expected[] = {1, 2, 3, 5, 8, 89};
    int n = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < n; i++) {
        int result = climbStairs(tests[i]);
        printf("n=%2d -> expected=%3d, got=%3d %s\n",
               tests[i], expected[i], result,
               result == expected[i] ? "OK" : "FAIL");
    }
    return 0;
}
