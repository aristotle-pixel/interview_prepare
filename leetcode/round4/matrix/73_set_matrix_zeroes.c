#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 73. Set Matrix Zeroes
// 思路: O(1)空间原地算法，用第一行和第一列作为标记数组；
//       先单独记录第一行/第一列自身是否含0，再用其余元素更新第一行/列标记，
//       最后根据标记将对应行列置0，最后处理第一行/列

void setZeroes(int** matrix, int matrixSize, int* matrixColSize) {
    int m = matrixSize;
    int n = matrixColSize[0];

    bool first_row_zero = false;
    bool first_col_zero = false;

    // 检查第一行是否含0
    for (int j = 0; j < n; j++) {
        if (matrix[0][j] == 0) { first_row_zero = true; break; }
    }
    // 检查第一列是否含0
    for (int i = 0; i < m; i++) {
        if (matrix[i][0] == 0) { first_col_zero = true; break; }
    }

    // 用第一行/列记录其余行列是否含0
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][j] == 0) {
                matrix[i][0] = 0;
                matrix[0][j] = 0;
            }
        }
    }

    // 根据标记置0（不处理第0行/列本身）
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                matrix[i][j] = 0;
            }
        }
    }

    // 处理第一行
    if (first_row_zero) {
        for (int j = 0; j < n; j++) matrix[0][j] = 0;
    }
    // 处理第一列
    if (first_col_zero) {
        for (int i = 0; i < m; i++) matrix[i][0] = 0;
    }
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

void print_matrix(int** mat, int m, int n) {
    for (int i = 0; i < m; i++) {
        printf("[");
        for (int j = 0; j < n; j++)
            printf("%d%s", mat[i][j], j < n - 1 ? "," : "");
        printf("]\n");
    }
}

int main() {
    // 测试用例1: [[1,1,1],[1,0,1],[1,1,1]] -> [[1,0,1],[0,0,0],[1,0,1]]
    {
        int data[] = {1,1,1, 1,0,1, 1,1,1};
        int m = 3, n = 3;
        int** mat = build_matrix(data, m, n);
        int col_sizes[] = {3, 3, 3};

        printf("Input:\n");
        print_matrix(mat, m, n);

        setZeroes(mat, m, col_sizes);

        printf("Expected: [[1,0,1],[0,0,0],[1,0,1]]\n");
        printf("Got:\n");
        print_matrix(mat, m, n);
        free_matrix(mat, m);
        printf("\n");
    }

    // 测试用例2: [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
    //         -> [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
    {
        int data[] = {0,1,2,0, 3,4,5,2, 1,3,1,5};
        int m = 3, n = 4;
        int** mat = build_matrix(data, m, n);
        int col_sizes[] = {4, 4, 4};

        printf("Input:\n");
        print_matrix(mat, m, n);

        setZeroes(mat, m, col_sizes);

        printf("Expected: [[0,0,0,0],[0,4,5,0],[0,3,1,0]]\n");
        printf("Got:\n");
        print_matrix(mat, m, n);
        free_matrix(mat, m);
    }

    return 0;
}
