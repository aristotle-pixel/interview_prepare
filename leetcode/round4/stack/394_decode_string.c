#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 394. Decode String
// 思路: 用两个栈模拟：count_stack存重复次数，str_stack存之前累积的字符串；
//       遇到数字：累积count；遇到'['：将当前count和当前字符串入栈，重置；
//       遇到']'：弹出count和之前字符串，将当前字符串重复count次拼接到之前字符串；
//       遇到字母：直接追加到当前字符串

#define MAX_STR 10000

char* decodeString(char* s) {
    int count_stack[MAX_STR];
    char* str_stack[MAX_STR];
    int top = 0;

    char* cur = (char*)malloc(MAX_STR);
    cur[0] = '\0';
    int cur_len = 0;

    int count = 0;
    int len = strlen(s);

    for (int i = 0; i < len; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            count = count * 10 + (c - '0');
        } else if (c == '[') {
            // 压栈
            count_stack[top] = count;
            str_stack[top] = (char*)malloc(cur_len + 1);
            memcpy(str_stack[top], cur, cur_len + 1);
            top++;
            // 重置
            count = 0;
            cur[0] = '\0';
            cur_len = 0;
        } else if (c == ']') {
            // 弹栈
            top--;
            int repeat = count_stack[top];
            char* prev = str_stack[top];
            int prev_len = strlen(prev);

            // 构建 prev + cur * repeat
            int new_len = prev_len + cur_len * repeat;
            char* new_str = (char*)malloc(new_len + 1);
            memcpy(new_str, prev, prev_len);
            for (int k = 0; k < repeat; k++) {
                memcpy(new_str + prev_len + k * cur_len, cur, cur_len);
            }
            new_str[new_len] = '\0';

            free(prev);
            free(cur);
            cur = new_str;
            cur_len = new_len;
        } else {
            // 普通字母
            cur[cur_len++] = c;
            cur[cur_len] = '\0';
        }
    }

    return cur;
}

int main() {
    // 测试用例1: "3[a]2[bc]" -> "aaabcbc"
    {
        char* res = decodeString("3[a]2[bc]");
        printf("Input: \"3[a]2[bc]\"\n");
        printf("Expected: \"aaabcbc\"\n");
        printf("Got:      \"%s\"\n\n", res);
        free(res);
    }

    // 测试用例2: "3[a2[c]]" -> "accaccacc"
    {
        char* res = decodeString("3[a2[c]]");
        printf("Input: \"3[a2[c]]\"\n");
        printf("Expected: \"accaccacc\"\n");
        printf("Got:      \"%s\"\n\n", res);
        free(res);
    }

    // 测试用例3: "2[abc]3[cd]ef" -> "abcabccdcdcdef"
    {
        char* res = decodeString("2[abc]3[cd]ef");
        printf("Input: \"2[abc]3[cd]ef\"\n");
        printf("Expected: \"abcabccdcdcdef\"\n");
        printf("Got:      \"%s\"\n\n", res);
        free(res);
    }

    // 测试用例4: "abc" -> "abc"（无括号）
    {
        char* res = decodeString("abc");
        printf("Input: \"abc\"\n");
        printf("Expected: \"abc\"\n");
        printf("Got:      \"%s\"\n", res);
        free(res);
    }

    return 0;
}
