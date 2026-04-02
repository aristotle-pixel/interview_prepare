#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 79. Word Search
// 思路: DFS回溯，从每个格子出发尝试匹配word；访问时将格子临时标记为'#'防止重复，
//       回溯时还原；四方向递归，word全部匹配则返回true

static int g_rows, g_cols;
static char** g_board;

bool dfs(int r, int c, const char* word, int idx) {
    if (word[idx] == '\0') return true;
    if (r < 0 || r >= g_rows || c < 0 || c >= g_cols) return false;
    if (g_board[r][c] != word[idx]) return false;

    char tmp = g_board[r][c];
    g_board[r][c] = '#'; // 标记已访问

    bool found = dfs(r + 1, c, word, idx + 1) ||
                 dfs(r - 1, c, word, idx + 1) ||
                 dfs(r, c + 1, word, idx + 1) ||
                 dfs(r, c - 1, word, idx + 1);

    g_board[r][c] = tmp; // 回溯还原
    return found;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word) {
    g_rows = boardSize;
    g_cols = boardColSize[0];
    g_board = board;

    for (int r = 0; r < g_rows; r++) {
        for (int c = 0; c < g_cols; c++) {
            if (dfs(r, c, word, 0)) return true;
        }
    }
    return false;
}

// 辅助：构建和打印二维字符板
void print_board(char** board, int m, int n) {
    for (int i = 0; i < m; i++) {
        printf("[");
        for (int j = 0; j < n; j++) {
            printf("%c%s", board[i][j], j < n - 1 ? "," : "");
        }
        printf("]\n");
    }
}

int main() {
    // 测试用例1: board=[["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word="ABCCED" -> true
    {
        char row0[] = "ABCE";
        char row1[] = "SFCS";
        char row2[] = "ADEE";
        char* board[] = {row0, row1, row2};
        int col_sizes[] = {4, 4, 4};

        bool res = exist(board, 3, col_sizes, "ABCCED");
        printf("Input: word=\"ABCCED\"\n");
        printf("Expected: true\n");
        printf("Got:      %s\n\n", res ? "true" : "false");
    }

    // 测试用例2: word="SEE" -> true
    {
        char row0[] = "ABCE";
        char row1[] = "SFCS";
        char row2[] = "ADEE";
        char* board[] = {row0, row1, row2};
        int col_sizes[] = {4, 4, 4};

        bool res = exist(board, 3, col_sizes, "SEE");
        printf("Input: word=\"SEE\"\n");
        printf("Expected: true\n");
        printf("Got:      %s\n\n", res ? "true" : "false");
    }

    // 测试用例3: word="ABCB" -> false（不能重复使用同一格子）
    {
        char row0[] = "ABCE";
        char row1[] = "SFCS";
        char row2[] = "ADEE";
        char* board[] = {row0, row1, row2};
        int col_sizes[] = {4, 4, 4};

        bool res = exist(board, 3, col_sizes, "ABCB");
        printf("Input: word=\"ABCB\"\n");
        printf("Expected: false\n");
        printf("Got:      %s\n", res ? "true" : "false");
    }

    return 0;
}
