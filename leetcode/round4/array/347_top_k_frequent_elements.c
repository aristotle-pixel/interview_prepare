#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 347. Top K Frequent Elements
// 思路: 哈希计数 + 桶排序
//       1. 用哈希表统计每个元素频率（线性探测开放寻址）
//       2. 以频率为下标建桶（桶大小为numsSize+1）
//       3. 从高频桶往低频桶遍历，收集k个元素

#define HASH_SIZE 20011

typedef struct {
    int key;
    int count;
    int used;
} HashEntry;

static HashEntry table[HASH_SIZE];

static void hashInit(void) {
    memset(table, 0, sizeof(table));
}

static void hashInc(int key) {
    int idx = ((unsigned int)key) % HASH_SIZE;
    while (table[idx].used && table[idx].key != key) {
        idx = (idx + 1) % HASH_SIZE;
    }
    if (!table[idx].used) {
        table[idx].used = 1;
        table[idx].key = key;
        table[idx].count = 0;
    }
    table[idx].count++;
}

int* topKFrequent(int* nums, int numsSize, int k, int* returnSize) {
    hashInit();

    // 统计频率
    for (int i = 0; i < numsSize; i++) {
        hashInc(nums[i]);
    }

    // 建桶：bucket[freq] 存放该频率的元素列表
    int** bucket = (int**)calloc(numsSize + 1, sizeof(int*));
    int* bucketSize = (int*)calloc(numsSize + 1, sizeof(int));
    for (int f = 0; f <= numsSize; f++) {
        bucket[f] = (int*)malloc(numsSize * sizeof(int));
    }

    // 将哈希表中的元素放入对应频率桶
    for (int i = 0; i < HASH_SIZE; i++) {
        if (table[i].used) {
            int freq = table[i].count;
            bucket[freq][bucketSize[freq]++] = table[i].key;
        }
    }

    // 从高频到低频收集k个
    int* result = (int*)malloc(k * sizeof(int));
    int cnt = 0;
    for (int f = numsSize; f >= 1 && cnt < k; f--) {
        for (int j = 0; j < bucketSize[f] && cnt < k; j++) {
            result[cnt++] = bucket[f][j];
        }
    }

    for (int f = 0; f <= numsSize; f++) free(bucket[f]);
    free(bucket);
    free(bucketSize);

    *returnSize = k;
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

    // 测试用例1: [1,1,1,2,2,3], k=2 -> [1,2]
    int nums1[] = {1, 1, 1, 2, 2, 3};
    result = topKFrequent(nums1, 6, 2, &returnSize);
    printf("Test1: expected=[1,2], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例2: [1], k=1 -> [1]
    int nums2[] = {1};
    result = topKFrequent(nums2, 1, 1, &returnSize);
    printf("Test2: expected=[1], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    // 测试用例3: [4,1,1,2,2,3,3,3], k=3 -> 含3和频率2的两个元素
    int nums3[] = {4, 1, 1, 2, 2, 3, 3, 3};
    result = topKFrequent(nums3, 8, 3, &returnSize);
    printf("Test3: expected contains [3] and 2 of [1,2,4], got=");
    printArray(result, returnSize);
    printf("\n");
    free(result);

    return 0;
}
