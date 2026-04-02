#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 215. Kth Largest Element in an Array
// 思路: 快速选择(QuickSelect)，基于快排partition
//       每次partition后，若pivot位置 == n-k，即为第k大元素
//       否则递归左半或右半，平均O(n)时间

static void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// 以末尾元素为pivot，小的放左，大的放右，返回pivot最终位置
static int partition(int* nums, int left, int right) {
    int pivot = nums[right];
    int store = left;
    for (int i = left; i < right; i++) {
        if (nums[i] <= pivot) {
            swap(&nums[i], &nums[store]);
            store++;
        }
    }
    swap(&nums[store], &nums[right]);
    return store;
}

static int quickSelect(int* nums, int left, int right, int target) {
    if (left == right) return nums[left];
    int pivotIdx = partition(nums, left, right);
    if (pivotIdx == target) {
        return nums[pivotIdx];
    } else if (pivotIdx < target) {
        return quickSelect(nums, pivotIdx + 1, right, target);
    } else {
        return quickSelect(nums, left, pivotIdx - 1, target);
    }
}

int findKthLargest(int* nums, int numsSize, int k) {
    // 第k大 = 升序排列后下标为 numsSize-k 的元素
    return quickSelect(nums, 0, numsSize - 1, numsSize - k);
}

int main() {
    // 测试用例1: [3,2,1,5,6,4], k=2 -> 5
    int nums1[] = {3, 2, 1, 5, 6, 4};
    printf("Test1: expected=5, got=%d\n", findKthLargest(nums1, 6, 2));

    // 测试用例2: [3,2,3,1,2,4,5,5,6], k=4 -> 4
    int nums2[] = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    printf("Test2: expected=4, got=%d\n", findKthLargest(nums2, 9, 4));

    // 测试用例3: [1], k=1 -> 1
    int nums3[] = {1};
    printf("Test3: expected=1, got=%d\n", findKthLargest(nums3, 1, 1));

    // 测试用例4: [2,1], k=1 -> 2
    int nums4[] = {2, 1};
    printf("Test4: expected=2, got=%d\n", findKthLargest(nums4, 2, 1));

    // 测试用例5: [2,1], k=2 -> 1
    int nums5[] = {2, 1};
    printf("Test5: expected=1, got=%d\n", findKthLargest(nums5, 2, 2));

    return 0;
}
