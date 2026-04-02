#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 5. Longest Palindromic Substring
// 思路: 中心扩展法，遍历每个位置作为奇数/偶数回文的中心向外扩展
//       记录最长回文的起始位置，最后截取返回，O(n^2) 时间，O(1) 空间

// 从 left/right 向外扩展，返回回文长度
int expand(const char *s, int left, int right, int len) {
    while (left >= 0 && right < len && s[left] == s[right]) {
        left--;
        right++;
    }
    // 回文区间为 [left+1, right-1]，长度 = right - left - 1
    return right - left - 1;
}

char *longestPalindrome(char *s) {
    int len = (int)strlen(s);
    if (len == 0) {
        char *res = (char *)malloc(1);
        res[0] = '\0';
        return res;
    }

    int start = 0, maxLen = 1;

    for (int i = 0; i < len; i++) {
        int odd  = expand(s, i, i,     len);  // 奇数长度
        int even = expand(s, i, i + 1, len);  // 偶数长度
        int best = odd > even ? odd : even;
        if (best > maxLen) {
            maxLen = best;
            start  = i - (best - 1) / 2;
        }
    }

    char *result = (char *)malloc((maxLen + 1) * sizeof(char));
    strncpy(result, s + start, maxLen);
    result[maxLen] = '\0';
    return result;
}

int main() {
    // 测试1: "babad" -> "bab" 或 "aba"
    {
        char s[] = "babad";
        char *result = longestPalindrome(s);
        int ok = (strcmp(result, "bab") == 0 || strcmp(result, "aba") == 0);
        printf("Test1: input=\"babad\", got=\"%s\" %s\n", result, ok ? "OK" : "FAIL");
        free(result);
    }
    // 测试2: "cbbd" -> "bb"
    {
        char s[] = "cbbd";
        char *result = longestPalindrome(s);
        printf("Test2: input=\"cbbd\", got=\"%s\", expected=\"bb\" %s\n",
               result, strcmp(result, "bb") == 0 ? "OK" : "FAIL");
        free(result);
    }
    // 测试3: "a" -> "a"
    {
        char s[] = "a";
        char *result = longestPalindrome(s);
        printf("Test3: input=\"a\", got=\"%s\", expected=\"a\" %s\n",
               result, strcmp(result, "a") == 0 ? "OK" : "FAIL");
        free(result);
    }
    // 测试4: "racecar" -> "racecar"
    {
        char s[] = "racecar";
        char *result = longestPalindrome(s);
        printf("Test4: input=\"racecar\", got=\"%s\", expected=\"racecar\" %s\n",
               result, strcmp(result, "racecar") == 0 ? "OK" : "FAIL");
        free(result);
    }
    // 测试5: "abacaba" -> "abacaba"
    {
        char s[] = "abacaba";
        char *result = longestPalindrome(s);
        printf("Test5: input=\"abacaba\", got=\"%s\", expected=\"abacaba\" %s\n",
               result, strcmp(result, "abacaba") == 0 ? "OK" : "FAIL");
        free(result);
    }
    return 0;
}
