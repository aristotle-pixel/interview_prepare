#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 1143. Longest Common Subsequence
// 思路: 2D DP，dp[i][j] 表示 text1[0..i-1] 与 text2[0..j-1] 的最长公共子序列长度
//       若 text1[i-1] == text2[j-1]，则 dp[i][j] = dp[i-1][j-1] + 1
//       否则 dp[i][j] = max(dp[i-1][j], dp[i][j-1])

int longestCommonSubsequence(char* text1, char* text2) {
    int m = strlen(text1);
    int n = strlen(text2);

    // 分配 (m+1) x (n+1) 的二维数组，初始化为 0
    int** dp = (int**)malloc((m + 1) * sizeof(int*));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int*)calloc(n + 1, sizeof(int));
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                int a = dp[i - 1][j];
                int b = dp[i][j - 1];
                dp[i][j] = a > b ? a : b;
            }
        }
    }

    int result = dp[m][n];

    for (int i = 0; i <= m; i++) {
        free(dp[i]);
    }
    free(dp);

    return result;
}

int main() {
    // 测试用例 1: "abcde" 和 "ace" -> 3 (公共子序列 "ace")
    printf("Test 1: expected=3, got=%d\n",
           longestCommonSubsequence("abcde", "ace"));

    // 测试用例 2: "abc" 和 "abc" -> 3 (完全相同)
    printf("Test 2: expected=3, got=%d\n",
           longestCommonSubsequence("abc", "abc"));

    // 测试用例 3: "abc" 和 "def" -> 0 (无公共字符)
    printf("Test 3: expected=0, got=%d\n",
           longestCommonSubsequence("abc", "def"));

    // 测试用例 4: "bl" 和 "yby" -> 1
    printf("Test 4: expected=1, got=%d\n",
           longestCommonSubsequence("bl", "yby"));

    // 测试用例 5: 单字符相同
    printf("Test 5: expected=1, got=%d\n",
           longestCommonSubsequence("a", "a"));

    // 测试用例 6: 单字符不同
    printf("Test 6: expected=0, got=%d\n",
           longestCommonSubsequence("a", "b"));

    return 0;
}
