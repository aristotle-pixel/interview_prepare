#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 46. Permutations
// 思路: 用 used[] 标记已使用的元素，递归回溯枚举每个位置放哪个数
//       当 path 长度等于 n 时记录一个排列

// 全局辅助变量
static int  g_n;
static int* g_path;
static bool* g_used;
static int** g_result;
static int  g_count;

void backtrack(int* nums, int depth) {
    if (depth == g_n) {
        // 复制当前路径到结果集
        int* perm = (int*)malloc(g_n * sizeof(int));
        memcpy(perm, g_path, g_n * sizeof(int));
        g_result[g_count++] = perm;
        return;
    }
    for (int i = 0; i < g_n; i++) {
        if (g_used[i]) continue;
        g_used[i] = true;
        g_path[depth] = nums[i];
        backtrack(nums, depth + 1);
        g_used[i] = false;
    }
}

// returnSize: 排列总数
// returnColumnSizes: 每个排列的元素个数（均为 n）
int** permute(int* nums, int numsSize,
              int* returnSize, int** returnColumnSizes) {
    // n! 种排列，最大 n=6 -> 720
    int maxPerms = 1;
    for (int i = 1; i <= numsSize; i++) maxPerms *= i;

    g_n      = numsSize;
    g_path   = (int*)malloc(numsSize * sizeof(int));
    g_used   = (bool*)calloc(numsSize, sizeof(bool));
    g_result = (int**)malloc(maxPerms * sizeof(int*));
    g_count  = 0;

    backtrack(nums, 0);

    *returnSize = g_count;
    *returnColumnSizes = (int*)malloc(g_count * sizeof(int));
    for (int i = 0; i < g_count; i++) {
        (*returnColumnSizes)[i] = numsSize;
    }

    free(g_path);
    free(g_used);

    return g_result;
}

int main() {
    // 测试用例 1: [1,2,3] -> 6 种全排列
    int nums1[] = {1, 2, 3};
    int returnSize1;
    int* colSizes1;
    int** res1 = permute(nums1, 3, &returnSize1, &colSizes1);
    printf("Test 1: [1,2,3] -> %d permutations (expected=6)\n", returnSize1);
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

    // 测试用例 2: [0,1] -> 2 种全排列
    int nums2[] = {0, 1};
    int returnSize2;
    int* colSizes2;
    int** res2 = permute(nums2, 2, &returnSize2, &colSizes2);
    printf("Test 2: [0,1] -> %d permutations (expected=2)\n", returnSize2);
    for (int i = 0; i < returnSize2; i++) {
        printf("  [");
        for (int j = 0; j < colSizes2[i]; j++) {
            printf("%d%s", res2[i][j], j + 1 < colSizes2[i] ? "," : "");
        }
        printf("]\n");
        free(res2[i]);
    }
    free(res2);
    free(colSizes2);

    // 测试用例 3: [1] -> 1 种全排列
    int nums3[] = {1};
    int returnSize3;
    int* colSizes3;
    int** res3 = permute(nums3, 1, &returnSize3, &colSizes3);
    printf("Test 3: [1] -> %d permutations (expected=1)\n", returnSize3);
    for (int i = 0; i < returnSize3; i++) {
        printf("  [%d]\n", res3[i][0]);
        free(res3[i]);
    }
    free(res3);
    free(colSizes3);

    return 0;
}
