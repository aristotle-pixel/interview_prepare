#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 152. Maximum Product Subarray
// 思路: 同时维护以当前元素结尾的最大积 curMax 和最小积 curMin
//       遇到负数时交换两者（负数使大变小、小变大），全局维护 result

int maxProduct(int *nums, int numsSize) {
    int curMax = nums[0];
    int curMin = nums[0];
    int result = nums[0];

    for (int i = 1; i < numsSize; i++) {
        // 遇到负数，交换 max 和 min
        if (nums[i] < 0) {
            int tmp = curMax;
            curMax = curMin;
            curMin = tmp;
        }
        // 要么延续之前子数组，要么从当前位置重新开始
        int extMax = curMax * nums[i];
        curMax = nums[i] > extMax ? nums[i] : extMax;
        int extMin = curMin * nums[i];
        curMin = nums[i] < extMin ? nums[i] : extMin;

        if (curMax > result) result = curMax;
    }
    return result;
}

int main() {
    // 测试1: [2,3,-2,4] -> 6
    {
        int nums[] = {2, 3, -2, 4};
        int result = maxProduct(nums, 4);
        printf("Test1: expected=6,  got=%d %s\n", result, result == 6  ? "OK" : "FAIL");
    }
    // 测试2: [-2,0,-1] -> 0
    {
        int nums[] = {-2, 0, -1};
        int result = maxProduct(nums, 3);
        printf("Test2: expected=0,  got=%d %s\n", result, result == 0  ? "OK" : "FAIL");
    }
    // 测试3: [-2] -> -2
    {
        int nums[] = {-2};
        int result = maxProduct(nums, 1);
        printf("Test3: expected=-2, got=%d %s\n", result, result == -2 ? "OK" : "FAIL");
    }
    // 测试4: [-2,3,-4] -> 24
    {
        int nums[] = {-2, 3, -4};
        int result = maxProduct(nums, 3);
        printf("Test4: expected=24, got=%d %s\n", result, result == 24 ? "OK" : "FAIL");
    }
    // 测试5: [0,2] -> 2
    {
        int nums[] = {0, 2};
        int result = maxProduct(nums, 2);
        printf("Test5: expected=2,  got=%d %s\n", result, result == 2  ? "OK" : "FAIL");
    }
    return 0;
}
