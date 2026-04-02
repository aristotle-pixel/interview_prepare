#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 33. Search in Rotated Sorted Array
// 思路: 标准二分，每次通过比较 nums[mid] 与 nums[left] 判断哪半段有序
//       再根据 target 是否落在有序区间内收缩边界

int search(int* nums, int numsSize, int target) {
    int left = 0, right = numsSize - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) return mid;

        // 左半段 [left, mid] 有序
        if (nums[left] <= nums[mid]) {
            if (nums[left] <= target && target < nums[mid]) {
                right = mid - 1;  // target 在左半段
            } else {
                left = mid + 1;   // target 在右半段
            }
        } else {
            // 右半段 [mid, right] 有序
            if (nums[mid] < target && target <= nums[right]) {
                left = mid + 1;   // target 在右半段
            } else {
                right = mid - 1;  // target 在左半段
            }
        }
    }
    return -1;
}

int main() {
    // 测试用例 1: [4,5,6,7,0,1,2], target=0 -> 4
    int nums1[] = {4, 5, 6, 7, 0, 1, 2};
    printf("Test 1: expected=4,  got=%d\n", search(nums1, 7, 0));

    // 测试用例 2: [4,5,6,7,0,1,2], target=3 -> -1
    printf("Test 2: expected=-1, got=%d\n", search(nums1, 7, 3));

    // 测试用例 3: [1], target=0 -> -1
    int nums3[] = {1};
    printf("Test 3: expected=-1, got=%d\n", search(nums3, 1, 0));

    // 测试用例 4: [1], target=1 -> 0
    printf("Test 4: expected=0,  got=%d\n", search(nums3, 1, 1));

    // 测试用例 5: [3,1], target=1 -> 1
    int nums5[] = {3, 1};
    printf("Test 5: expected=1,  got=%d\n", search(nums5, 2, 1));

    // 测试用例 6: [5,1,3], target=5 -> 0
    int nums6[] = {5, 1, 3};
    printf("Test 6: expected=0,  got=%d\n", search(nums6, 3, 5));

    return 0;
}
