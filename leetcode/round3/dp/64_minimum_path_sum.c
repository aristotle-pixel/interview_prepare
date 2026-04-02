#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 题目: 64. Minimum Path Sum
// 思路: 2D DP，dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
//       原地修改 grid 节省空间，第一行/列单独初始化

int minPathSum(int **grid, int m, int n) {
    // 初始化第一行
    for (int j = 1; j < n; j++)
        grid[0][j] += grid[0][j - 1];

    // 初始化第一列
    for (int i = 1; i < m; i++)
        grid[i][0] += grid[i - 1][0];

    // 填充剩余格子
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            int top  = grid[i - 1][j];
            int left = grid[i][j - 1];
            grid[i][j] += top < left ? top : left;
        }
    }
    return grid[m - 1][n - 1];
}

int **makeGrid(int data[], int m, int n) {
    int **grid = (int **)malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) {
        grid[i] = (int *)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
            grid[i][j] = data[i * n + j];
    }
    return grid;
}

void freeGrid(int **grid, int m) {
    for (int i = 0; i < m; i++) free(grid[i]);
    free(grid);
}

int main() {
    // 测试1: [[1,3,1],[1,5,1],[4,2,1]] -> 7
    {
        int data[] = {1,3,1, 1,5,1, 4,2,1};
        int **grid = makeGrid(data, 3, 3);
        int result = minPathSum(grid, 3, 3);
        printf("Test1: expected=7,  got=%d %s\n", result, result == 7  ? "OK" : "FAIL");
        freeGrid(grid, 3);
    }
    // 测试2: [[1,2,3],[4,5,6]] -> 12
    {
        int data[] = {1,2,3, 4,5,6};
        int **grid = makeGrid(data, 2, 3);
        int result = minPathSum(grid, 2, 3);
        printf("Test2: expected=12, got=%d %s\n", result, result == 12 ? "OK" : "FAIL");
        freeGrid(grid, 2);
    }
    // 测试3: [[1]] -> 1
    {
        int data[] = {1};
        int **grid = makeGrid(data, 1, 1);
        int result = minPathSum(grid, 1, 1);
        printf("Test3: expected=1,  got=%d %s\n", result, result == 1  ? "OK" : "FAIL");
        freeGrid(grid, 1);
    }
    return 0;
}
