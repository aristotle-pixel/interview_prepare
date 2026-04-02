#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 17. Letter Combinations of a Phone Number
// 思路: 回溯，phone_map映射每个数字对应的字母，递归逐位选择字母拼接到path，
//       到达digits末尾时将path加入结果

static const char* phone_map[] = {
    "",     // 0
    "",     // 1
    "abc",  // 2
    "def",  // 3
    "ghi",  // 4
    "jkl",  // 5
    "mno",  // 6
    "pqrs", // 7
    "tuv",  // 8
    "wxyz"  // 9
};

static char** g_result;
static int g_size;
static char g_path[20];

void bt(const char* digits, int index, int len) {
    if (index == len) {
        g_result[g_size] = (char*)malloc(len + 1);
        memcpy(g_result[g_size], g_path, len + 1);
        g_size++;
        return;
    }
    const char* letters = phone_map[digits[index] - '0'];
    int n = strlen(letters);
    for (int i = 0; i < n; i++) {
        g_path[index] = letters[i];
        g_path[index + 1] = '\0';
        bt(digits, index + 1, len);
    }
}

char** letterCombinations(char* digits, int* returnSize) {
    *returnSize = 0;
    if (!digits || digits[0] == '\0') return NULL;

    int len = strlen(digits);
    int max_size = 1;
    for (int i = 0; i < len; i++) max_size *= 4;
    g_result = (char**)malloc(max_size * sizeof(char*));
    g_size = 0;

    bt(digits, 0, len);
    *returnSize = g_size;
    return g_result;
}

int main() {
    // 测试用例1: "23" -> ["ad","ae","af","bd","be","bf","cd","ce","cf"]
    {
        int size = 0;
        char** res = letterCombinations("23", &size);
        printf("Input: \"23\", size=%d\n", size);
        printf("Expected: [ad,ae,af,bd,be,bf,cd,ce,cf]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++) {
            printf("%s%s", res[i], i < size - 1 ? "," : "");
            free(res[i]);
        }
        printf("]\n\n");
        free(res);
    }

    // 测试用例2: "" -> []
    {
        int size = 0;
        letterCombinations("", &size);
        printf("Input: \"\", size=%d (expected 0)\n\n", size);
    }

    // 测试用例3: "2" -> ["a","b","c"]
    {
        int size = 0;
        char** res = letterCombinations("2", &size);
        printf("Input: \"2\", size=%d\n", size);
        printf("Expected: [a,b,c]\n");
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
