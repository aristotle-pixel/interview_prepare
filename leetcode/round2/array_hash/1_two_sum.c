#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 1. two sum
// 函数签名:
// int* twoSum(int* nums, int numsSize, int target, int* returnSize);
//
// 示例:
// 输入: nums=[2,7,11,15], target=9
// 输出: [0,1]

// TODO: 在这里实现
#define BUCKET_SIZE 10000

struct Node {
    int key;
    int val;
    struct Node *next;
} Node;

struct HashTable {
    int size;
    struct Node **buckets;
};

struct HashTable *initHashTable()
{
    struct HashTable *htable = malloc(sizeof(struct HashTable));
    if (!htable) return NULL;
    htable->buckets = malloc(sizeof(struct Node *) * BUCKET_SIZE);
    if (!htable->buckets) return NULL;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        htable->buckets[i] = NULL;
    }
    htable->size = 0;
    return htable;
}

int hash_func(int key)
{
    if (key < 0) key = -key;
    return key % BUCKET_SIZE;
}

void put(struct HashTable *htable, int key, int val)
{
    int idx = hash_func(key);
    struct Node *cur = htable->buckets[idx];

    while (cur) {
        if (cur->key == key) {
            cur->val = val;
            return;
        }
        cur = cur->next;
    }

    if (!cur) {
        struct Node *new_node = malloc(sizeof(struct Node));
        new_node->key = key;
        new_node->val = val;
        new_node->next = htable->buckets[idx];
        htable->buckets[idx] = new_node;
        htable->size++;
    }
}

int get(struct HashTable *htable, int key) {
    int idx = hash_func(key);
    struct Node *cur = htable->buckets[idx];

    while (cur) {
        if (cur->key == key) {
            return cur->val;
        }
        cur = cur->next;
    }

    return -1;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize)
{
    struct HashTable *htable = initHashTable();
    int *res = calloc(2, sizeof(int));
    for (int i = 0 ; i < numsSize; i++) {
        if (get(htable, target - nums[i]) != -1) {
            res[0] = get(htable, target - nums[i]);
            res[1] = i;
            *returnSize = 2;
            return res;
        } else {
            put(htable, nums[i], i);
        }
    }
    return res;
}

int main() {
    int returnSize;
    int *res;

    // 普通情况
    int a[] = {2,7,11,15};
    res = twoSum(a, 4, 9, &returnSize);
    printf("期望 [0,1]: [%d,%d]\n", res[0], res[1]);

    // index=0 的情况
    int b[] = {0,4,3,0};
    res = twoSum(b, 4, 0, &returnSize);
    printf("期望 [0,3]: [%d,%d]\n", res[0], res[1]);

    // 负数
    int c[] = {-3,4,3,90};
    res = twoSum(c, 4, 0, &returnSize);
    printf("期望 [0,2]: [%d,%d]\n", res[0], res[1]);

    // 相同元素
    int d[] = {3,3};
    res = twoSum(d, 2, 6, &returnSize);
    printf("期望 [0,1]: [%d,%d]\n", res[0], res[1]);

    return 0;
}
