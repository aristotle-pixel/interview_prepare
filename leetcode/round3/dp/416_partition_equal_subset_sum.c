#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 416. Partition Equal Subset Sum
// 思路: 0/1 背包，目标容量 target = sum/2
//       dp[j] 表示能否从数组中选出若干数使得和恰好为 j
//       状态转移: 逆序遍历 j，dp[j] |= dp[j - nums[i]]

bool canPartition(int* nums, int numsSize) {
    int sum = 0;
    for (int i = 0; i < numsSize; i++) {
        sum += nums[i];
    }

    // 总和为奇数，无法等分
    if (sum % 2 != 0) return false;

    int target = sum / 2;

    // dp[j] = 能否凑出和为 j
    bool* dp = (bool*)calloc(target + 1, sizeof(bool));
    dp[0] = true;  // 空集和为 0

    for (int i = 0; i < numsSize; i++) {
        // 逆序遍历防止同一元素被重复使用
        for (int j = target; j >= nums[i]; j--) {
            dp[j] = dp[j] || dp[j - nums[i]];
        }
    }

    bool result = dp[target];
    free(dp);
    return result;
}

int main() {
    // 测试用例 1: [1,5,11,5] -> true (子集 [1,5,5] 和 [11] 各为 11)
    int nums1[] = {1, 5, 11, 5};
    printf("Test 1: expected=true,  got=%s\n",
           canPartition(nums1, 4) ? "true" : "false");

    // 测试用例 2: [1,2,3,5] -> false (无法等分)
    int nums2[] = {1, 2, 3, 5};
    printf("Test 2: expected=false, got=%s\n",
           canPartition(nums2, 4) ? "true" : "false");

    // 测试用例 3: [1,1] -> true
    int nums3[] = {1, 1};
    printf("Test 3: expected=true,  got=%s\n",
           canPartition(nums3, 2) ? "true" : "false");

    // 测试用例 4: [2,2,3,5] -> false (sum=12, target=6, 无法凑出)
    int nums4[] = {2, 2, 3, 5};
    printf("Test 4: expected=false, got=%s\n",
           canPartition(nums4, 4) ? "true" : "false");

    // 测试用例 5: [3,3,3,4,5] -> true (sum=18, target=9, [3,3,3]和[4,5])
    int nums5[] = {3, 3, 3, 4, 5};
    printf("Test 5: expected=true,  got=%s\n",
           canPartition(nums5, 5) ? "true" : "false");

    return 0;
}
