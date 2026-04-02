#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 560. Subarray Sum Equals K
// 思路: 前缀和 + 哈希表
//       设前缀和为prefix，若 prefix-k 之前出现过，
//       则从那个位置到当前位置的子数组和为k
//       哈希表 count[prefix] 记录该前缀和出现次数
//       初始 count[0]=1（空前缀）

#define HASH_SIZE 40009

typedef struct Node {
    int key;
    int val;
    struct Node* next;
} Node;

static Node* hashMap[HASH_SIZE];
static Node pool[200010];
static int poolIdx;

static void mapInit(void) {
    memset(hashMap, 0, sizeof(hashMap));
    poolIdx = 0;
}

static int mapGet(int key) {
    unsigned int idx = (unsigned int)key % HASH_SIZE;
    Node* cur = hashMap[idx];
    while (cur) {
        if (cur->key == key) return cur->val;
        cur = cur->next;
    }
    return 0;
}

static void mapInc(int key) {
    unsigned int idx = (unsigned int)key % HASH_SIZE;
    Node* cur = hashMap[idx];
    while (cur) {
        if (cur->key == key) { cur->val++; return; }
        cur = cur->next;
    }
    Node* node = &pool[poolIdx++];
    node->key = key;
    node->val = 1;
    node->next = hashMap[idx];
    hashMap[idx] = node;
}

int subarraySum(int* nums, int numsSize, int k) {
    mapInit();
    mapInc(0);  // 前缀和为0出现1次
    int prefix = 0;
    int count = 0;
    for (int i = 0; i < numsSize; i++) {
        prefix += nums[i];
        count += mapGet(prefix - k);
        mapInc(prefix);
    }
    return count;
}

int main() {
    // 测试用例1: [1,1,1], k=2 -> 2
    int nums1[] = {1, 1, 1};
    printf("Test1: expected=2, got=%d\n", subarraySum(nums1, 3, 2));

    // 测试用例2: [1,2,3], k=3 -> 2  ([1,2] 和 [3])
    int nums2[] = {1, 2, 3};
    printf("Test2: expected=2, got=%d\n", subarraySum(nums2, 3, 3));

    // 测试用例3: [1], k=0 -> 0
    int nums3[] = {1};
    printf("Test3: expected=0, got=%d\n", subarraySum(nums3, 1, 0));

    // 测试用例4: 含负数 [1,-1,1], k=1 -> 3
    int nums4[] = {1, -1, 1};
    printf("Test4: expected=3, got=%d\n", subarraySum(nums4, 3, 1));

    // 测试用例5: [3,4,7,2,-3,1,4,2], k=7 -> 4
    int nums5[] = {3, 4, 7, 2, -3, 1, 4, 2};
    printf("Test5: expected=4, got=%d\n", subarraySum(nums5, 8, 7));

    return 0;
}
