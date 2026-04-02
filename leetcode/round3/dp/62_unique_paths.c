#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 62. Unique Paths
// 思路: 2D DP，dp[i][j] = dp[i-1][j] + dp[i][j-1]，第一行和第一列全为1
//       用滚动一维数组优化，dp[j] += dp[j-1]

int uniquePaths(int m, int n) {
    int *dp = (int *)malloc(n * sizeof(int));
    for (int j = 0; j < n; j++) dp[j] = 1;

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j - 1];
        }
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}

int main() {
    // {m, n, expected}
    int tests[][3] = {
        {1, 1,  1},
        {2, 2,  2},
        {3, 7, 28},
        {3, 2,  3},
        {7, 3, 28},
        {3, 3,  6},
    };
    int count = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < count; i++) {
        int m = tests[i][0], n = tests[i][1], exp = tests[i][2];
        int result = uniquePaths(m, n);
        printf("m=%d, n=%d -> expected=%d, got=%d %s\n",
               m, n, exp, result, result == exp ? "OK" : "FAIL");
    }
    return 0;
}
