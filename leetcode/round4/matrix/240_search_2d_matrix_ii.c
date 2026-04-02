#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 240. Search a 2D Matrix II
// 思路: 从右上角出发，当前值 > target 则左移（排除当前列），
//       当前值 < target 则下移（排除当前行），相等则找到；
//       时间复杂度 O(m+n)

bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target) {
    int m = matrixSize;
    int n = matrixColSize[0];

    int r = 0, c = n - 1; // 从右上角开始
    while (r < m && c >= 0) {
        if (matrix[r][c] == target) return true;
        else if (matrix[r][c] > target) c--; // 当前列太大，左移
        else r++;                             // 当前行太小，下移
    }
    return false;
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
    // 矩阵: [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]]
    int data[] = {
        1, 4, 7,11,15,
        2, 5, 8,12,19,
        3, 6, 9,16,22,
       10,13,14,17,24,
       18,21,23,26,30
    };
    int m = 5, n = 5;
    int col_sizes[] = {5, 5, 5, 5, 5};

    // 测试用例1: target=5 -> true
    {
        int** mat = build_matrix(data, m, n);
        bool res = searchMatrix(mat, m, col_sizes, 5);
        printf("target=5, Expected: true,  Got: %s\n", res ? "true" : "false");
        free_matrix(mat, m);
    }

    // 测试用例2: target=20 -> false
    {
        int** mat = build_matrix(data, m, n);
        bool res = searchMatrix(mat, m, col_sizes, 20);
        printf("target=20, Expected: false, Got: %s\n", res ? "true" : "false");
        free_matrix(mat, m);
    }

    // 测试用例3: target=1 -> true（左上角）
    {
        int** mat = build_matrix(data, m, n);
        bool res = searchMatrix(mat, m, col_sizes, 1);
        printf("target=1, Expected: true,  Got: %s\n", res ? "true" : "false");
        free_matrix(mat, m);
    }

    // 测试用例4: target=30 -> true（右下角）
    {
        int** mat = build_matrix(data, m, n);
        bool res = searchMatrix(mat, m, col_sizes, 30);
        printf("target=30, Expected: true,  Got: %s\n", res ? "true" : "false");
        free_matrix(mat, m);
    }

    // 测试用例5: target=0 -> false（小于最小值）
    {
        int** mat = build_matrix(data, m, n);
        bool res = searchMatrix(mat, m, col_sizes, 0);
        printf("target=0, Expected: false, Got: %s\n", res ? "true" : "false");
        free_matrix(mat, m);
    }

    return 0;
}
