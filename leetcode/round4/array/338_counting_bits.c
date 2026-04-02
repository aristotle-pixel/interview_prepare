#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 338. Counting Bits
// 思路: 动态规划，dp[i] = dp[i>>1] + (i&1)
//       i右移一位等于i/2，其1的个数只差最低位
//       若i为奇数则+1，偶数则不加

int* countBits(int n, int* returnSize) {
    int* dp = (int*)malloc((n + 1) * sizeof(int));
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i >> 1] + (i & 1);
    }
    *returnSize = n + 1;
    return dp;
}

static void printArray(int* arr, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(",");
    }
    printf("]");
}

int main() {
    int returnSize;
    int* result;

    // 测试用例1: n=2 -> [0,1,1]
    result = countBits(2, &returnSize);
    printf("Test1: expected=[0,1,1], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例2: n=5 -> [0,1,1,2,1,2]
    result = countBits(5, &returnSize);
    printf("Test2: expected=[0,1,1,2,1,2], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例3: n=0 -> [0]
    result = countBits(0, &returnSize);
    printf("Test3: expected=[0], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例4: n=8 -> [0,1,1,2,1,2,2,3,1]
    result = countBits(8, &returnSize);
    printf("Test4: expected=[0,1,1,2,1,2,2,3,1], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    return 0;
}
