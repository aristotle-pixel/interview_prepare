#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 139. Word Break
// 思路: DP，dp[i] 表示 s[0..i-1] 能否被字典中的单词分割
//       对每个位置 i，枚举所有 j < i，若 dp[j] 为 true 且 s[j..i-1] 在字典中，则 dp[i] = true

bool wordBreak(char* s, char** wordDict, int wordDictSize) {
    int n = strlen(s);

    // dp[i] = s[0..i-1] 能否被分割，dp[0] = true（空字符串可分割）
    bool* dp = (bool*)calloc(n + 1, sizeof(bool));
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (!dp[j]) continue;
            // 检查 s[j..i-1] 是否在字典中
            int wordLen = i - j;
            for (int k = 0; k < wordDictSize; k++) {
                int dictLen = strlen(wordDict[k]);
                if (dictLen == wordLen &&
                    strncmp(s + j, wordDict[k], wordLen) == 0) {
                    dp[i] = true;
                    break;
                }
            }
            if (dp[i]) break;
        }
    }

    bool result = dp[n];
    free(dp);
    return result;
}

int main() {
    // 测试用例 1: s="leetcode", dict=["leet","code"] -> true
    char* dict1[] = {"leet", "code"};
    printf("Test 1: expected=true,  got=%s\n",
           wordBreak("leetcode", dict1, 2) ? "true" : "false");

    // 测试用例 2: s="applepenapple", dict=["apple","pen"] -> true
    char* dict2[] = {"apple", "pen"};
    printf("Test 2: expected=true,  got=%s\n",
           wordBreak("applepenapple", dict2, 2) ? "true" : "false");

    // 测试用例 3: s="catsandog", dict=["cats","dog","sand","and","cat"] -> false
    char* dict3[] = {"cats", "dog", "sand", "and", "cat"};
    printf("Test 3: expected=false, got=%s\n",
           wordBreak("catsandog", dict3, 5) ? "true" : "false");

    // 测试用例 4: s="cars", dict=["car","ca","rs"] -> true
    char* dict4[] = {"car", "ca", "rs"};
    printf("Test 4: expected=true,  got=%s\n",
           wordBreak("cars", dict4, 3) ? "true" : "false");

    // 测试用例 5: s="a", dict=["b"] -> false
    char* dict5[] = {"b"};
    printf("Test 5: expected=false, got=%s\n",
           wordBreak("a", dict5, 1) ? "true" : "false");

    return 0;
}
