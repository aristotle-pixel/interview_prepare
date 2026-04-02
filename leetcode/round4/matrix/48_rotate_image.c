#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 48. Rotate Image
// 思路: 原地旋转90度（顺时针）
//       步骤1：转置矩阵（matrix[i][j] <-> matrix[j][i]）
//       步骤2：每行左右翻转（matrix[i][j] <-> matrix[i][n-1-j]）

void rotate(int** matrix, int matrixSize, int* matrixColSize) {
    int n = matrixSize;
    // 步骤1：转置
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int tmp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = tmp;
        }
    }
    // 步骤2：每行翻转
    for (int i = 0; i < n; i++) {
        int left = 0, right = n - 1;
        while (left < right) {
            int tmp = matrix[i][left];
            matrix[i][left] = matrix[i][right];
            matrix[i][right] = tmp;
            left++;
            right--;
        }
    }
}

void print_matrix(int** mat, int n) {
    for (int i = 0; i < n; i++) {
        printf("[");
        for (int j = 0; j < n; j++) {
            printf("%d%s", mat[i][j], j < n - 1 ? "," : "");
        }
        printf("]\n");
    }
}

// 构建n×n矩阵
int** build_matrix(int* data, int n) {
    int** mat = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        mat[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            mat[i][j] = data[i * n + j];
        }
    }
    return mat;
}

void free_matrix(int** mat, int n) {
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
}

int main() {
    // 测试用例1: [[1,2,3],[4,5,6],[7,8,9]] -> [[7,4,1],[8,5,2],[9,6,3]]
    {
        int data[] = {1,2,3, 4,5,6, 7,8,9};
        int n = 3;
        int** mat = build_matrix(data, n);
        int col_sizes[] = {3, 3, 3};

        printf("Input:\n");
        print_matrix(mat, n);

        rotate(mat, n, col_sizes);

        printf("Expected: [[7,4,1],[8,5,2],[9,6,3]]\n");
        printf("Got:\n");
        print_matrix(mat, n);
        free_matrix(mat, n);
        printf("\n");
    }

    // 测试用例2: [[5,1,9,11],[2,4,8,10],[13,3,6,7],[15,14,12,16]]
    //         -> [[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]
    {
        int data[] = {5,1,9,11, 2,4,8,10, 13,3,6,7, 15,14,12,16};
        int n = 4;
        int** mat = build_matrix(data, n);
        int col_sizes[] = {4, 4, 4, 4};

        printf("Input:\n");
        print_matrix(mat, n);

        rotate(mat, n, col_sizes);

        printf("Expected: [[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]\n");
        printf("Got:\n");
        print_matrix(mat, n);
        free_matrix(mat, n);
    }

    return 0;
}
