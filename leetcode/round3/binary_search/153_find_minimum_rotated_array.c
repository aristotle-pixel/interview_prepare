#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 153. Find Minimum in Rotated Sorted Array
// 思路: 二分找旋转点（最小值）
//       若 nums[mid] > nums[right]，说明最小值在右半段，left = mid + 1
//       否则最小值在左半段（含 mid），right = mid

int findMin(int* nums, int numsSize) {
    int left = 0, right = numsSize - 1;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] > nums[right]) {
            // 最小值必在 mid 右侧
            left = mid + 1;
        } else {
            // 最小值在 mid 或其左侧
            right = mid;
        }
    }
    return nums[left];
}

int main() {
    // 测试用例 1: [3,4,5,1,2] -> 1
    int nums1[] = {3, 4, 5, 1, 2};
    printf("Test 1: expected=1, got=%d\n", findMin(nums1, 5));

    // 测试用例 2: [4,5,6,7,0,1,2] -> 0
    int nums2[] = {4, 5, 6, 7, 0, 1, 2};
    printf("Test 2: expected=0, got=%d\n", findMin(nums2, 7));

    // 测试用例 3: [11,13,15,17] -> 11 (未旋转)
    int nums3[] = {11, 13, 15, 17};
    printf("Test 3: expected=11, got=%d\n", findMin(nums3, 4));

    // 测试用例 4: [2,1] -> 1
    int nums4[] = {2, 1};
    printf("Test 4: expected=1, got=%d\n", findMin(nums4, 2));

    // 测试用例 5: [1] -> 1
    int nums5[] = {1};
    printf("Test 5: expected=1, got=%d\n", findMin(nums5, 1));

    // 测试用例 6: [5,1,2,3,4] -> 1
    int nums6[] = {5, 1, 2, 3, 4};
    printf("Test 6: expected=1, got=%d\n", findMin(nums6, 5));

    return 0;
}
