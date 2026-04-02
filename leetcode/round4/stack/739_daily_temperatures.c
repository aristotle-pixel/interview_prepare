#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 739. Daily Temperatures
// 思路: 单调递减栈存储索引；遍历每个温度，若当前温度大于栈顶索引对应的温度，
//       则弹出栈顶并计算天数差（当前索引 - 栈顶索引）；将当前索引入栈；
//       栈中剩余的索引对应的结果为0（已初始化为0）

int* dailyTemperatures(int* temperatures, int temperaturesSize, int* returnSize) {
    int* res = (int*)calloc(temperaturesSize, sizeof(int));
    int* stack = (int*)malloc(temperaturesSize * sizeof(int)); // 存索引
    int top = 0; // 栈顶指针（下一个空位）

    for (int i = 0; i < temperaturesSize; i++) {
        // 当前温度比栈顶更高，弹出并计算
        while (top > 0 && temperatures[i] > temperatures[stack[top - 1]]) {
            int idx = stack[--top];
            res[idx] = i - idx;
        }
        stack[top++] = i;
    }

    free(stack);
    *returnSize = temperaturesSize;
    return res;
}

int main() {
    // 测试用例1: [73,74,75,71,69,72,76,73] -> [1,1,4,2,1,1,0,0]
    {
        int temps[] = {73,74,75,71,69,72,76,73};
        int n = 8;
        int size = 0;
        int* res = dailyTemperatures(temps, n, &size);
        printf("Input: [73,74,75,71,69,72,76,73]\n");
        printf("Expected: [1,1,4,2,1,1,0,0]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n\n");
        free(res);
    }

    // 测试用例2: [30,40,50,60] -> [1,1,1,0]（单调递增）
    {
        int temps[] = {30,40,50,60};
        int n = 4;
        int size = 0;
        int* res = dailyTemperatures(temps, n, &size);
        printf("Input: [30,40,50,60]\n");
        printf("Expected: [1,1,1,0]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n\n");
        free(res);
    }

    // 测试用例3: [30,60,90] -> [1,1,0]
    {
        int temps[] = {30,60,90};
        int n = 3;
        int size = 0;
        int* res = dailyTemperatures(temps, n, &size);
        printf("Input: [30,60,90]\n");
        printf("Expected: [1,1,0]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n\n");
        free(res);
    }

    // 测试用例4: [90,80,70,60] -> [0,0,0,0]（单调递减）
    {
        int temps[] = {90,80,70,60};
        int n = 4;
        int size = 0;
        int* res = dailyTemperatures(temps, n, &size);
        printf("Input: [90,80,70,60]\n");
        printf("Expected: [0,0,0,0]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n");
        free(res);
    }

    return 0;
}
