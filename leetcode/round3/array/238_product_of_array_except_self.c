#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 238. Product of Array Except Self
// 思路: 前缀积 x 后缀积，不使用除法，O(n) 时间，O(1) 额外空间（输出数组不计）
//       第一遍：output[i] = nums[0..i-1] 的乘积（左侧前缀积）
//       第二遍：从右向左累乘后缀积，直接更新 output[i]

int *productExceptSelf(int *nums, int numsSize, int *returnSize) {
    *returnSize = numsSize;
    int *output = (int *)malloc(numsSize * sizeof(int));

    // 第一遍：左侧前缀积
    output[0] = 1;
    for (int i = 1; i < numsSize; i++) {
        output[i] = output[i - 1] * nums[i - 1];
    }

    // 第二遍：从右向左乘以后缀积
    int right = 1;
    for (int i = numsSize - 1; i >= 0; i--) {
        output[i] *= right;
        right *= nums[i];
    }
    return output;
}

void printArray(int *arr, int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(",");
    }
    printf("]");
}

int arrEqual(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main() {
    // 测试1: [1,2,3,4] -> [24,12,8,6]
    {
        int nums[]     = {1, 2, 3, 4};
        int expected[] = {24, 12, 8, 6};
        int retSize;
        int *result = productExceptSelf(nums, 4, &retSize);
        printf("Test1: ");
        printArray(nums, 4);
        printf(" -> got=");
        printArray(result, retSize);
        printf(", expected=");
        printArray(expected, 4);
        printf(" %s\n", arrEqual(result, expected, 4) ? "OK" : "FAIL");
        free(result);
    }
    // 测试2: [-1,1,0,-3,3] -> [0,0,9,0,0]
    {
        int nums[]     = {-1, 1, 0, -3, 3};
        int expected[] = {0, 0, 9, 0, 0};
        int retSize;
        int *result = productExceptSelf(nums, 5, &retSize);
        printf("Test2: ");
        printArray(nums, 5);
        printf(" -> got=");
        printArray(result, retSize);
        printf(", expected=");
        printArray(expected, 5);
        printf(" %s\n", arrEqual(result, expected, 5) ? "OK" : "FAIL");
        free(result);
    }
    // 测试3: [2,3] -> [3,2]
    {
        int nums[]     = {2, 3};
        int expected[] = {3, 2};
        int retSize;
        int *result = productExceptSelf(nums, 2, &retSize);
        printf("Test3: ");
        printArray(nums, 2);
        printf(" -> got=");
        printArray(result, retSize);
        printf(", expected=");
        printArray(expected, 2);
        printf(" %s\n", arrEqual(result, expected, 2) ? "OK" : "FAIL");
        free(result);
    }
    // 测试4: [1,2,3,4,5] -> [120,60,40,30,24]
    {
        int nums[]     = {1, 2, 3, 4, 5};
        int expected[] = {120, 60, 40, 30, 24};
        int retSize;
        int *result = productExceptSelf(nums, 5, &retSize);
        printf("Test4: ");
        printArray(nums, 5);
        printf(" -> got=");
        printArray(result, retSize);
        printf(", expected=");
        printArray(expected, 5);
        printf(" %s\n", arrEqual(result, expected, 5) ? "OK" : "FAIL");
        free(result);
    }
    return 0;
}
