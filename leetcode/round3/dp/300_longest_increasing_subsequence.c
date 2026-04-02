#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 300. Longest Increasing Subsequence
// 思路: O(n^2) DP，dp[i] 表示以 nums[i] 结尾的最长严格递增子序列长度
//       dp[i] = max(dp[j] + 1) for all j < i where nums[j] < nums[i]，初始全为1

int lengthOfLIS(int *nums, int numsSize) {
    if (numsSize == 0) return 0;

    int *dp = (int *)malloc(numsSize * sizeof(int));
    for (int i = 0; i < numsSize; i++) dp[i] = 1;

    int result = 1;
    for (int i = 1; i < numsSize; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) {
                if (dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > result) result = dp[i];
    }
    free(dp);
    return result;
}

int main() {
    // 测试1: [10,9,2,5,3,7,101,18] -> 4
    {
        int nums[] = {10, 9, 2, 5, 3, 7, 101, 18};
        int result = lengthOfLIS(nums, 8);
        printf("Test1: expected=4, got=%d %s\n", result, result == 4 ? "OK" : "FAIL");
    }
    // 测试2: [0,1,0,3,2,3] -> 4
    {
        int nums[] = {0, 1, 0, 3, 2, 3};
        int result = lengthOfLIS(nums, 6);
        printf("Test2: expected=4, got=%d %s\n", result, result == 4 ? "OK" : "FAIL");
    }
    // 测试3: [7,7,7,7,7] -> 1
    {
        int nums[] = {7, 7, 7, 7, 7};
        int result = lengthOfLIS(nums, 5);
        printf("Test3: expected=1, got=%d %s\n", result, result == 1 ? "OK" : "FAIL");
    }
    // 测试4: [1] -> 1
    {
        int nums[] = {1};
        int result = lengthOfLIS(nums, 1);
        printf("Test4: expected=1, got=%d %s\n", result, result == 1 ? "OK" : "FAIL");
    }
    // 测试5: [1,3,6,7,9,4,10,5,6] -> 6
    {
        int nums[] = {1, 3, 6, 7, 9, 4, 10, 5, 6};
        int result = lengthOfLIS(nums, 9);
        printf("Test5: expected=6, got=%d %s\n", result, result == 6 ? "OK" : "FAIL");
    }
    return 0;
}
