#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 22. Generate Parentheses
// 思路: 回溯，维护open和close计数器；open<n时可以添加'('，close<open时可以添加')'，
//       当两者都等于n时得到一个合法组合

static char** g_result;
static int g_size;
static char g_path[32];

void bt(int open, int close, int n) {
    if (close == n) {
        g_result[g_size] = (char*)malloc(2 * n + 1);
        strcpy(g_result[g_size], g_path);
        g_size++;
        return;
    }
    int pos = open + close;
    if (open < n) {
        g_path[pos] = '(';
        g_path[pos + 1] = '\0';
        bt(open + 1, close, n);
    }
    if (close < open) {
        g_path[pos] = ')';
        g_path[pos + 1] = '\0';
        bt(open, close + 1, n);
    }
}

char** generateParenthesis(int n, int* returnSize) {
    // Catalan number C(2n, n)/(n+1), 上界用 2^(2n)
    int max_size = 1 << (2 * n);
    g_result = (char**)malloc(max_size * sizeof(char*));
    g_size = 0;
    g_path[0] = '\0';

    bt(0, 0, n);
    *returnSize = g_size;
    return g_result;
}

int main() {
    // 测试用例1: n=3 -> ["((()))","(()())","(())()","()(())","()()()"]
    {
        int size = 0;
        char** res = generateParenthesis(3, &size);
        printf("Input: n=3, size=%d\n", size);
        printf("Expected: [((())),(()()), (())(),  ()(()),  ()()()]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++) {
            printf("%s%s", res[i], i < size - 1 ? "," : "");
            free(res[i]);
        }
        printf("]\n\n");
        free(res);
    }

    // 测试用例2: n=1 -> ["()"]
    {
        int size = 0;
        char** res = generateParenthesis(1, &size);
        printf("Input: n=1, size=%d\n", size);
        printf("Expected: [()]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++) {
            printf("%s%s", res[i], i < size - 1 ? "," : "");
            free(res[i]);
        }
        printf("]\n\n");
        free(res);
    }

    // 测试用例3: n=2 -> ["(())","()()"]
    {
        int size = 0;
        char** res = generateParenthesis(2, &size);
        printf("Input: n=2, size=%d\n", size);
        printf("Expected: [(()),()()]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++) {
            printf("%s%s", res[i], i < size - 1 ? "," : "");
            free(res[i]);
        }
        printf("]\n");
        free(res);
    }

    return 0;
}
