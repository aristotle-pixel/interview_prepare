#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 78. Subsets
// 思路: 回溯，start 控制从哪个位置开始选，每进入一层递归就记录当前路径为一个子集
//       这样天然枚举了所有 2^n 个子集（包括空集）

static int  g_n;
static int* g_path;
static int  g_pathLen;
static int** g_result;
static int* g_colSizes;
static int  g_count;

void backtrack(int* nums, int start) {
    // 每个节点（包括根节点）都是一个子集
    int* sub = (int*)malloc(g_pathLen * sizeof(int));
    memcpy(sub, g_path, g_pathLen * sizeof(int));
    g_result[g_count]   = sub;
    g_colSizes[g_count] = g_pathLen;
    g_count++;

    for (int i = start; i < g_n; i++) {
        g_path[g_pathLen++] = nums[i];
        backtrack(nums, i + 1);
        g_pathLen--;
    }
}

int** subsets(int* nums, int numsSize,
              int* returnSize, int** returnColumnSizes) {
    // 共 2^n 个子集
    int total = 1 << numsSize;

    g_n       = numsSize;
    g_path    = (int*)malloc(numsSize * sizeof(int));
    g_pathLen = 0;
    g_result  = (int**)malloc(total * sizeof(int*));
    g_colSizes = (int*)malloc(total * sizeof(int));
    g_count   = 0;

    backtrack(nums, 0);

    *returnSize = g_count;
    *returnColumnSizes = g_colSizes;

    free(g_path);
    return g_result;
}

int main() {
    // 测试用例 1: [1,2,3] -> 8 个子集
    int nums1[] = {1, 2, 3};
    int returnSize1;
    int* colSizes1;
    int** res1 = subsets(nums1, 3, &returnSize1, &colSizes1);
    printf("Test 1: [1,2,3] -> %d subsets (expected=8)\n", returnSize1);
    for (int i = 0; i < returnSize1; i++) {
        printf("  [");
        for (int j = 0; j < colSizes1[i]; j++) {
            printf("%d%s", res1[i][j], j + 1 < colSizes1[i] ? "," : "");
        }
        printf("]\n");
        free(res1[i]);
    }
    free(res1);
    free(colSizes1);

    // 测试用例 2: [0] -> 2 个子集 ([] 和 [0])
    int nums2[] = {0};
    int returnSize2;
    int* colSizes2;
    int** res2 = subsets(nums2, 1, &returnSize2, &colSizes2);
    printf("Test 2: [0] -> %d subsets (expected=2)\n", returnSize2);
    for (int i = 0; i < returnSize2; i++) {
        printf("  [");
        for (int j = 0; j < colSizes2[i]; j++) {
            printf("%d", res2[i][j]);
        }
        printf("]\n");
        free(res2[i]);
    }
    free(res2);
    free(colSizes2);

    // 测试用例 3: [1,2] -> 4 个子集
    int nums3[] = {1, 2};
    int returnSize3;
    int* colSizes3;
    int** res3 = subsets(nums3, 2, &returnSize3, &colSizes3);
    printf("Test 3: [1,2] -> %d subsets (expected=4)\n", returnSize3);
    for (int i = 0; i < returnSize3; i++) {
        printf("  [");
        for (int j = 0; j < colSizes3[i]; j++) {
            printf("%d%s", res3[i][j], j + 1 < colSizes3[i] ? "," : "");
        }
        printf("]\n");
        free(res3[i]);
    }
    free(res3);
    free(colSizes3);

    return 0;
}
