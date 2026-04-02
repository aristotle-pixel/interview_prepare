#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 39. Combination Sum
// 思路: 先排序，回溯从start位置开始枚举candidates，每个元素可重复选择（递归时start不变），
//       target减到0时记录结果；target<0或当前候选>target时剪枝

static int** g_result;
static int* g_col_sizes;
static int g_size;
static int g_path[200];
static int g_path_len;

void bt(int* candidates, int cand_size, int target, int start) {
    if (target == 0) {
        g_result[g_size] = (int*)malloc(g_path_len * sizeof(int));
        memcpy(g_result[g_size], g_path, g_path_len * sizeof(int));
        g_col_sizes[g_size] = g_path_len;
        g_size++;
        return;
    }
    for (int i = start; i < cand_size; i++) {
        if (candidates[i] > target) break; // 剪枝（已排序）
        g_path[g_path_len++] = candidates[i];
        bt(candidates, cand_size, target - candidates[i], i);
        g_path_len--;
    }
}

int cmp(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int** combinationSum(int* candidates, int candidatesSize, int target,
                     int* returnSize, int** returnColumnSizes) {
    qsort(candidates, candidatesSize, sizeof(int), cmp);

    int max_size = 500;
    g_result = (int**)malloc(max_size * sizeof(int*));
    g_col_sizes = (int*)malloc(max_size * sizeof(int));
    g_size = 0;
    g_path_len = 0;

    bt(candidates, candidatesSize, target, 0);

    *returnSize = g_size;
    *returnColumnSizes = g_col_sizes;
    return g_result;
}

void print_result(int** res, int size, int* col_sizes) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("[");
        for (int j = 0; j < col_sizes[i]; j++) {
            printf("%d%s", res[i][j], j < col_sizes[i] - 1 ? "," : "");
        }
        printf("]%s", i < size - 1 ? "," : "");
        free(res[i]);
    }
    printf("]\n");
}

int main() {
    // 测试用例1: candidates=[2,3,6,7], target=7 -> [[2,2,3],[7]]
    {
        int cands[] = {2, 3, 6, 7};
        int size = 0;
        int* col_sizes = NULL;
        int** res = combinationSum(cands, 4, 7, &size, &col_sizes);
        printf("Input: [2,3,6,7], target=7\n");
        printf("Expected: [[2,2,3],[7]]\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
        printf("\n");
    }

    // 测试用例2: candidates=[2,3,5], target=8 -> [[2,2,2,2],[2,3,3],[3,5]]
    {
        int cands[] = {2, 3, 5};
        int size = 0;
        int* col_sizes = NULL;
        int** res = combinationSum(cands, 3, 8, &size, &col_sizes);
        printf("Input: [2,3,5], target=8\n");
        printf("Expected: [[2,2,2,2],[2,3,3],[3,5]]\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
        printf("\n");
    }

    // 测试用例3: candidates=[2], target=1 -> []
    {
        int cands[] = {2};
        int size = 0;
        int* col_sizes = NULL;
        int** res = combinationSum(cands, 1, 1, &size, &col_sizes);
        printf("Input: [2], target=1\n");
        printf("Expected: []\n");
        printf("Got:      ");
        print_result(res, size, col_sizes);
        free(res);
        free(col_sizes);
    }

    return 0;
}
