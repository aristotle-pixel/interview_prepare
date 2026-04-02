#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 118. Pascal's Triangle
// 思路: 逐行构建，每行首尾为1，中间元素 = 上一行左右相邻元素之和
//       动态分配二维数组，通过 returnSize 和 returnColumnSizes 传出信息

int **generate(int numRows, int *returnSize, int **returnColumnSizes) {
    *returnSize = numRows;
    int **triangle = (int **)malloc(numRows * sizeof(int *));
    *returnColumnSizes = (int *)malloc(numRows * sizeof(int));

    for (int i = 0; i < numRows; i++) {
        int cols = i + 1;
        (*returnColumnSizes)[i] = cols;
        triangle[i] = (int *)malloc(cols * sizeof(int));
        triangle[i][0] = 1;
        triangle[i][cols - 1] = 1;
        for (int j = 1; j < cols - 1; j++) {
            triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
        }
    }
    return triangle;
}

void printTriangle(int **triangle, int numRows, int *colSizes) {
    for (int i = 0; i < numRows; i++) {
        printf("  Row %d: [", i + 1);
        for (int j = 0; j < colSizes[i]; j++) {
            printf("%d", triangle[i][j]);
            if (j < colSizes[i] - 1) printf(",");
        }
        printf("]\n");
    }
}

void freeTriangle(int **triangle, int numRows) {
    for (int i = 0; i < numRows; i++) free(triangle[i]);
    free(triangle);
}

int main() {
    // 测试1: numRows=5，验证第5行 [1,4,6,4,1]
    {
        int returnSize;
        int *colSizes;
        int **triangle = generate(5, &returnSize, &colSizes);
        printf("Test1: numRows=5\n");
        printTriangle(triangle, returnSize, colSizes);
        int expected5[] = {1, 4, 6, 4, 1};
        int ok = 1;
        for (int j = 0; j < 5; j++)
            if (triangle[4][j] != expected5[j]) { ok = 0; break; }
        printf("  Row5 check: %s\n\n", ok ? "OK" : "FAIL");
        freeTriangle(triangle, returnSize);
        free(colSizes);
    }
    // 测试2: numRows=1
    {
        int returnSize;
        int *colSizes;
        int **triangle = generate(1, &returnSize, &colSizes);
        printf("Test2: numRows=1\n");
        printTriangle(triangle, returnSize, colSizes);
        printf("  Row1 check: %s\n\n", triangle[0][0] == 1 ? "OK" : "FAIL");
        freeTriangle(triangle, returnSize);
        free(colSizes);
    }
    // 测试3: numRows=6，验证第6行 [1,5,10,10,5,1]
    {
        int returnSize;
        int *colSizes;
        int **triangle = generate(6, &returnSize, &colSizes);
        printf("Test3: numRows=6\n");
        printTriangle(triangle, returnSize, colSizes);
        int expected6[] = {1, 5, 10, 10, 5, 1};
        int ok = 1;
        for (int j = 0; j < 6; j++)
            if (triangle[5][j] != expected6[j]) { ok = 0; break; }
        printf("  Row6 check: %s\n", ok ? "OK" : "FAIL");
        freeTriangle(triangle, returnSize);
        free(colSizes);
    }
    return 0;
}
