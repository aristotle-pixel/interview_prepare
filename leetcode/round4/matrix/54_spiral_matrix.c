#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 54. Spiral Matrix
// 思路: 维护四个边界 top/bottom/left/right，按右->下->左->上顺序螺旋遍历，
//       每走完一行/列就收缩对应边界，直到所有元素被访问

int* spiralOrder(int** matrix, int matrixSize, int* matrixColSize, int* returnSize) {
    int m = matrixSize;
    int n = matrixColSize[0];
    *returnSize = m * n;
    int* res = (int*)malloc(m * n * sizeof(int));
    int idx = 0;

    int top = 0, bottom = m - 1, left = 0, right = n - 1;

    while (top <= bottom && left <= right) {
        // 向右
        for (int c = left; c <= right; c++)
            res[idx++] = matrix[top][c];
        top++;

        // 向下
        for (int r = top; r <= bottom; r++)
            res[idx++] = matrix[r][right];
        right--;

        // 向左（需判断还有行）
        if (top <= bottom) {
            for (int c = right; c >= left; c--)
                res[idx++] = matrix[bottom][c];
            bottom--;
        }

        // 向上（需判断还有列）
        if (left <= right) {
            for (int r = bottom; r >= top; r--)
                res[idx++] = matrix[r][left];
            left++;
        }
    }

    return res;
}

int** build_matrix(int* data, int m, int n) {
    int** mat = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++) {
        mat[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            mat[i][j] = data[i * n + j];
        }
    }
    return mat;
}

void free_matrix(int** mat, int m) {
    for (int i = 0; i < m; i++) free(mat[i]);
    free(mat);
}

int main() {
    // 测试用例1: [[1,2,3],[4,5,6],[7,8,9]] -> [1,2,3,6,9,8,7,4,5]
    {
        int data[] = {1,2,3, 4,5,6, 7,8,9};
        int m = 3, n = 3;
        int** mat = build_matrix(data, m, n);
        int col_sizes[] = {3, 3, 3};
        int size = 0;

        int* res = spiralOrder(mat, m, col_sizes, &size);
        printf("Input: 3x3 matrix\n");
        printf("Expected: [1,2,3,6,9,8,7,4,5]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n\n");
        free(res);
        free_matrix(mat, m);
    }

    // 测试用例2: [[1,2,3,4],[5,6,7,8],[9,10,11,12]] -> [1,2,3,4,8,12,11,10,9,5,6,7]
    {
        int data[] = {1,2,3,4, 5,6,7,8, 9,10,11,12};
        int m = 3, n = 4;
        int** mat = build_matrix(data, m, n);
        int col_sizes[] = {4, 4, 4};
        int size = 0;

        int* res = spiralOrder(mat, m, col_sizes, &size);
        printf("Input: 3x4 matrix\n");
        printf("Expected: [1,2,3,4,8,12,11,10,9,5,6,7]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n\n");
        free(res);
        free_matrix(mat, m);
    }

    // 测试用例3: 单行 [[1,2,3]] -> [1,2,3]
    {
        int data[] = {1, 2, 3};
        int m = 1, n = 3;
        int** mat = build_matrix(data, m, n);
        int col_sizes[] = {3};
        int size = 0;

        int* res = spiralOrder(mat, m, col_sizes, &size);
        printf("Input: 1x3 matrix\n");
        printf("Expected: [1,2,3]\n");
        printf("Got:      [");
        for (int i = 0; i < size; i++)
            printf("%d%s", res[i], i < size - 1 ? "," : "");
        printf("]\n");
        free(res);
        free_matrix(mat, m);
    }

    return 0;
}
