#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 448. Find All Numbers Disappeared in an Array
// 思路: 原地标记法，O(n)时间O(1)额外空间
//       遍历数组，对每个值v，将 nums[|v|-1] 取负（若未负则取负）
//       第二次遍历，下标i处若为正数，则i+1是消失的数字

int* findDisappearedNumbers(int* nums, int numsSize, int* returnSize) {
    // 标记：访问到值v，就把下标v-1处的元素变负
    for (int i = 0; i < numsSize; i++) {
        int idx = (nums[i] > 0 ? nums[i] : -nums[i]) - 1;
        if (nums[idx] > 0) {
            nums[idx] = -nums[idx];
        }
    }

    // 收集仍为正数的下标
    int* result = (int*)malloc(numsSize * sizeof(int));
    int cnt = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] > 0) {
            result[cnt++] = i + 1;
        }
    }

    *returnSize = cnt;
    return result;
}

static void printArray(int* arr, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(",");
    }
    printf("]");
}

int main() {
    int returnSize;
    int* result;

    // 测试用例1: [4,3,2,7,8,2,3,1] -> [5,6]
    int nums1[] = {4, 3, 2, 7, 8, 2, 3, 1};
    result = findDisappearedNumbers(nums1, 8, &returnSize);
    printf("Test1: expected=[5,6], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例2: [1,1] -> [2]
    int nums2[] = {1, 1};
    result = findDisappearedNumbers(nums2, 2, &returnSize);
    printf("Test2: expected=[2], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例3: [2,2] -> [1]
    int nums3[] = {2, 2};
    result = findDisappearedNumbers(nums3, 2, &returnSize);
    printf("Test3: expected=[1], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例4: [1,2,3,4] -> [] 无消失数
    int nums4[] = {1, 2, 3, 4};
    result = findDisappearedNumbers(nums4, 4, &returnSize);
    printf("Test4: expected=[], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    return 0;
}
