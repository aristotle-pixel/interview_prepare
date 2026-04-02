#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 283. Move Zeroes
// 思路: 双指针，slow指向下一个非零写入位置
//       fast遍历，遇到非零元素写入slow位置，slow++
//       最后slow之后全部填0

void moveZeroes(int* nums, int numsSize) {
    int slow = 0;
    for (int fast = 0; fast < numsSize; fast++) {
        if (nums[fast] != 0) {
            nums[slow++] = nums[fast];
        }
    }
    while (slow < numsSize) {
        nums[slow++] = 0;
    }
}

static void printArray(int* nums, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", nums[i]);
        if (i < size - 1) printf(",");
    }
    printf("]");
}

int main() {
    // 测试用例1: [0,1,0,3,12] -> [1,3,12,0,0]
    int nums1[] = {0, 1, 0, 3, 12};
    moveZeroes(nums1, 5);
    printf("Test1: expected=[1,3,12,0,0], got=");
    printArray(nums1, 5);
    printf("\n");

    // 测试用例2: [0] -> [0]
    int nums2[] = {0};
    moveZeroes(nums2, 1);
    printf("Test2: expected=[0], got=");
    printArray(nums2, 1);
    printf("\n");

    // 测试用例3: 无零 [1,2,3] -> [1,2,3]
    int nums3[] = {1, 2, 3};
    moveZeroes(nums3, 3);
    printf("Test3: expected=[1,2,3], got=");
    printArray(nums3, 3);
    printf("\n");

    // 测试用例4: 全零 [0,0,0] -> [0,0,0]
    int nums4[] = {0, 0, 0};
    moveZeroes(nums4, 3);
    printf("Test4: expected=[0,0,0], got=");
    printArray(nums4, 3);
    printf("\n");

    // 测试用例5: [1,0,0,2] -> [1,2,0,0]
    int nums5[] = {1, 0, 0, 2};
    moveZeroes(nums5, 4);
    printf("Test5: expected=[1,2,0,0], got=");
    printArray(nums5, 4);
    printf("\n");

    return 0;
}
