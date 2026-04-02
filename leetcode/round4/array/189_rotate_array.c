#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 189. Rotate Array
// 思路: 三次翻转法
//       1. 翻转整个数组
//       2. 翻转前k个元素
//       3. 翻转剩余元素
//       k需要对numsSize取模处理边界

static void reverse(int* nums, int left, int right) {
    while (left < right) {
        int tmp = nums[left];
        nums[left] = nums[right];
        nums[right] = tmp;
        left++;
        right--;
    }
}

void rotate(int* nums, int numsSize, int k) {
    k = k % numsSize;
    if (k == 0) return;
    reverse(nums, 0, numsSize - 1);
    reverse(nums, 0, k - 1);
    reverse(nums, k, numsSize - 1);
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
    // 测试用例1: [1,2,3,4,5,6,7], k=3 -> [5,6,7,1,2,3,4]
    int nums1[] = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums1, 7, 3);
    printf("Test1: expected=[5,6,7,1,2,3,4], got=");
    printArray(nums1, 7);
    printf("\n");

    // 测试用例2: [-1,-100,3,99], k=2 -> [3,99,-1,-100]
    int nums2[] = {-1, -100, 3, 99};
    rotate(nums2, 4, 2);
    printf("Test2: expected=[3,99,-1,-100], got=");
    printArray(nums2, 4);
    printf("\n");

    // 测试用例3: k大于numsSize: [1,2], k=3 -> [2,1]
    int nums3[] = {1, 2};
    rotate(nums3, 2, 3);
    printf("Test3: expected=[2,1], got=");
    printArray(nums3, 2);
    printf("\n");

    // 测试用例4: k=0不变: [1,2,3], k=0 -> [1,2,3]
    int nums4[] = {1, 2, 3};
    rotate(nums4, 3, 0);
    printf("Test4: expected=[1,2,3], got=");
    printArray(nums4, 3);
    printf("\n");

    return 0;
}
