#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 131. Palindrome Partitioning
// 思路: 回溯，从start位置枚举所有结尾end，若s[start..end]是回文则加入当前路径，
//       递归处理剩余部分；到达字符串末尾时记录当前路径为一个结果

static char*** g_result;
static int* g_col_sizes;
static int g_size;

// 临时存储当前路径中的子串
static char* g_path[200];
static int g_path_len;

bool is_palindrome(const char* s, int left, int right) {
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}

void bt(const char* s, int start, int len) {
    if (start == len) {
        g_result[g_size] = (char**)malloc(g_path_len * sizeof(char*));
        for (int i = 0; i < g_path_len; i++) {
            g_result[g_size][i] = strdup(g_path[i]);
        }
        g_col_sizes[g_size] = g_path_len;
        g_size++;
        return;
    }
    for (int end = start; end < len; end++) {
        if (is_palindrome(s, start, end)) {
            // 截取子串 s[start..end]
            int sub_len = end - start + 1;
            char* sub = (char*)malloc(sub_len + 1);
            memcpy(sub, s + start, sub_len);
            sub[sub_len] = '\0';

            g_path[g_path_len++] = sub;
            bt(s, end + 1, len);
            free(g_path[--g_path_len]);
        }
    }
}

char*** partition(char* s, int* returnSize, int** returnColumnSizes) {
    int len = strlen(s);
    int max_size = 1024;
    g_result = (char***)malloc(max_size * sizeof(char**));
    g_col_sizes = (int*)malloc(max_size * sizeof(int));
    g_size = 0;
    g_path_len = 0;

    bt(s, 0, len);

    *returnSize = g_size;
    *returnColumnSizes = g_col_sizes;
    return g_result;
}

void print_result(char*** res, int size, int* col_sizes) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("[");
        for (int j = 0; j < col_sizes[i]; j++) {
            printf("\"%s\"%s", res[i][j], j < col_sizes[i] - 1 ? "," : "");
            free(res[i][j]);
        }
        printf("]%s", i < size - 1 ? "," : "");
        free(res[i]);
    }
    printf("]\n");
}

int main() {
    // 测试用例1: "aab" -> [["a","a","b"],["aa","b"]]
    {
        int size = 0;
        int* col_sizes = NULL;
        char*** res = partition("aab", &size, &col_sizes);
        printf("Input: \"aab\"\n");
        printf("Expected: [[\"a\",\"a\",\"b\"],[\"aa\",\"b\"]]\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
        printf("\n");
    }

    // 测试用例2: "a" -> [["a"]]
    {
        int size = 0;
        int* col_sizes = NULL;
        char*** res = partition("a", &size, &col_sizes);
        printf("Input: \"a\"\n");
        printf("Expected: [[\"a\"]]\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
        printf("\n");
    }

    // 测试用例3: "aba" -> [["a","b","a"],["aba"]]
    {
        int size = 0;
        int* col_sizes = NULL;
        char*** res = partition("aba", &size, &col_sizes);
        printf("Input: \"aba\"\n");
        printf("Expected: [[\"a\",\"b\",\"a\"],[\"aba\"]]\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
    }

    return 0;
}
