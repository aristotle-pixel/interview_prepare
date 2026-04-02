#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 169. Majority Element
// 思路: Boyer-Moore投票算法，维护候选值和计数器
//       遇到相同元素count++，不同元素count--，count为0时换候选
//       由于多数元素出现次数 > n/2，最终候选即答案

int majorityElement(int* nums, int numsSize) {
    int candidate = nums[0];
    int count = 1;
    for (int i = 1; i < numsSize; i++) {
        if (count == 0) {
            candidate = nums[i];
            count = 1;
        } else if (nums[i] == candidate) {
            count++;
        } else {
            count--;
        }
    }
    return candidate;
}

int main() {
    // 测试用例1: [3,2,3] -> 3
    int nums1[] = {3, 2, 3};
    printf("Test1: expected=3, got=%d\n", majorityElement(nums1, 3));

    // 测试用例2: [2,2,1,1,1,2,2] -> 2
    int nums2[] = {2, 2, 1, 1, 1, 2, 2};
    printf("Test2: expected=2, got=%d\n", majorityElement(nums2, 7));

    // 测试用例3: [1] -> 1
    int nums3[] = {1};
    printf("Test3: expected=1, got=%d\n", majorityElement(nums3, 1));

    // 测试用例4: [6,5,5] -> 5
    int nums4[] = {6, 5, 5};
    printf("Test4: expected=5, got=%d\n", majorityElement(nums4, 3));

    return 0;
}
