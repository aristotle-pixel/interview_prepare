#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 136. Single Number
// 思路: 所有数异或，相同的数XOR后为0，最终剩下只出现一次的数

int singleNumber(int* nums, int numsSize) {
    int result = 0;
    for (int i = 0; i < numsSize; i++) {
        result ^= nums[i];
    }
    return result;
}

int main() {
    // 测试用例1: [2,2,1] -> 1
    int nums1[] = {2, 2, 1};
    printf("Test1: expected=1, got=%d\n", singleNumber(nums1, 3));

    // 测试用例2: [4,1,2,1,2] -> 4
    int nums2[] = {4, 1, 2, 1, 2};
    printf("Test2: expected=4, got=%d\n", singleNumber(nums2, 5));

    // 测试用例3: [1] -> 1
    int nums3[] = {1};
    printf("Test3: expected=1, got=%d\n", singleNumber(nums3, 1));

    // 测试用例4: 负数 [-1,-1,-2] -> -2
    int nums4[] = {-1, -1, -2};
    printf("Test4: expected=-2, got=%d\n", singleNumber(nums4, 3));

    return 0;
}
