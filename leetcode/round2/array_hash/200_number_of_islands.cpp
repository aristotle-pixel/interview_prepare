#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
using namespace std;

// 题目: 200. number of islands
// 函数签名 (C++):
// int numIslands(vector<vector<char>>& grid);
//
// 示例:
// 输入: [[1,1,0],[1,1,0],[0,0,1]]
// 输出: 2

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// TODO: 在这里实现

void dfs(vector<vector<char>> &grid, int i, int j, int row, int col)
{
    if (i < 0 || j < 0 || i >= row || j >= col || grid[i][j] == '0') {
        return;
    }
    grid[i][j] = '0';
    dfs(grid, i - 1, j, row, col);
    dfs(grid, i, j - 1, row, col);
    dfs(grid, i + 1, j, row, col);
    dfs(grid, i, j + 1, row, col);
}

int numIslands(vector<vector<char>>& grid)
{
    int row = grid.size();
    int col = grid[0].size();
    int count = 0;

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (grid[i][j] == '1') {
                dfs(grid, i, j, row, col);
                count++;
            }
        }
    }
    return count;
}

int main() {
    vector<vector<char>> g1 = {{'1','1','0'},{'1','1','0'},{'0','0','1'}};
    cout << "期望 2: " << numIslands(g1) << endl;

    vector<vector<char>> g2 = {{'1','1','1'},{'0','1','0'},{'1','1','1'}};
    cout << "期望 1: " << numIslands(g2) << endl;

    vector<vector<char>> g3 = {{'1','0','1'},{'0','1','0'},{'1','0','1'}};
    cout << "期望 5: " << numIslands(g3) << endl;

    vector<vector<char>> g4 = {{'0'}};
    cout << "期望 0: " << numIslands(g4) << endl;

    return 0;
}
