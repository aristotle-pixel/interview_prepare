#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 72. Edit Distance
// 思路: 2D DP，dp[i][j] = word1[0..i-1] 转换为 word2[0..j-1] 的最小操作数
//       - word1[i-1]==word2[j-1]: dp[i][j] = dp[i-1][j-1]
//       - 否则: 1 + min(删除 dp[i-1][j], 插入 dp[i][j-1], 替换 dp[i-1][j-1])
//       用滚动一维数组优化空间

int minDistance(char *word1, char *word2) {
    int m = (int)strlen(word1);
    int n = (int)strlen(word2);

    int *dp = (int *)malloc((n + 1) * sizeof(int));
    for (int j = 0; j <= n; j++) dp[j] = j;

    for (int i = 1; i <= m; i++) {
        int prev = dp[0];   // 保存 dp[i-1][j-1]
        dp[0] = i;          // dp[i][0] = i
        for (int j = 1; j <= n; j++) {
            int temp = dp[j];  // 即将被覆盖的 dp[i-1][j]
            if (word1[i - 1] == word2[j - 1]) {
                dp[j] = prev;
            } else {
                int del     = dp[j];      // dp[i-1][j]
                int ins     = dp[j - 1];  // dp[i][j-1]
                int replace = prev;       // dp[i-1][j-1]
                int mn = del < ins ? del : ins;
                dp[j] = 1 + (mn < replace ? mn : replace);
            }
            prev = temp;
        }
    }
    int result = dp[n];
    free(dp);
    return result;
}

int main() {
    // 测试1: "horse" -> "ros" -> 3
    {
        char w1[] = "horse", w2[] = "ros";
        int result = minDistance(w1, w2);
        printf("Test1: \"%s\" -> \"%s\", expected=3, got=%d %s\n",
               w1, w2, result, result == 3 ? "OK" : "FAIL");
    }
    // 测试2: "intention" -> "execution" -> 5
    {
        char w1[] = "intention", w2[] = "execution";
        int result = minDistance(w1, w2);
        printf("Test2: \"%s\" -> \"%s\", expected=5, got=%d %s\n",
               w1, w2, result, result == 5 ? "OK" : "FAIL");
    }
    // 测试3: "" -> "" -> 0
    {
        char w1[] = "", w2[] = "";
        int result = minDistance(w1, w2);
        printf("Test3: \"\" -> \"\", expected=0, got=%d %s\n",
               result, result == 0 ? "OK" : "FAIL");
    }
    // 测试4: "" -> "abc" -> 3
    {
        char w1[] = "", w2[] = "abc";
        int result = minDistance(w1, w2);
        printf("Test4: \"\" -> \"abc\", expected=3, got=%d %s\n",
               result, result == 3 ? "OK" : "FAIL");
    }
    // 测试5: "abc" -> "abc" -> 0
    {
        char w1[] = "abc", w2[] = "abc";
        int result = minDistance(w1, w2);
        printf("Test5: \"abc\" -> \"abc\", expected=0, got=%d %s\n",
               result, result == 0 ? "OK" : "FAIL");
    }
    return 0;
}
