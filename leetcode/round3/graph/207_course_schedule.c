#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 207. Course Schedule
// 思路: 拓扑排序（Kahn 算法/BFS）检测有向图是否有环
//       统计每个节点的入度，将入度为 0 的节点入队
//       每次出队一个节点，将其所有邻居的入度减 1，若邻居入度降为 0 则入队
//       最终若处理的节点数等于 numCourses 则无环（可完成）

bool canFinish(int numCourses, int** prerequisites,
               int prerequisitesSize, int* prerequisitesColSize) {
    // 构建邻接表和入度数组
    int* indegree = (int*)calloc(numCourses, sizeof(int));

    // 邻接表：adj[u] 存储 u 的后继节点列表
    int** adj     = (int**)calloc(numCourses, sizeof(int*));
    int*  adjSize = (int*)calloc(numCourses, sizeof(int));
    int*  adjCap  = (int*)calloc(numCourses, sizeof(int));
    for (int i = 0; i < numCourses; i++) {
        adjCap[i] = 4;
        adj[i] = (int*)malloc(adjCap[i] * sizeof(int));
    }

    for (int i = 0; i < prerequisitesSize; i++) {
        int to   = prerequisites[i][0];
        int from = prerequisites[i][1];
        // from -> to（先修 from 才能选 to）
        if (adjSize[from] == adjCap[from]) {
            adjCap[from] *= 2;
            adj[from] = (int*)realloc(adj[from], adjCap[from] * sizeof(int));
        }
        adj[from][adjSize[from]++] = to;
        indegree[to]++;
    }

    // BFS 队列
    int* queue = (int*)malloc(numCourses * sizeof(int));
    int  head = 0, tail = 0;
    for (int i = 0; i < numCourses; i++) {
        if (indegree[i] == 0) {
            queue[tail++] = i;
        }
    }

    int processed = 0;
    while (head < tail) {
        int u = queue[head++];
        processed++;
        for (int i = 0; i < adjSize[u]; i++) {
            int v = adj[u][i];
            if (--indegree[v] == 0) {
                queue[tail++] = v;
            }
        }
    }

    // 释放资源
    for (int i = 0; i < numCourses; i++) free(adj[i]);
    free(adj);
    free(adjSize);
    free(adjCap);
    free(indegree);
    free(queue);

    return processed == numCourses;
}

int main() {
    // 测试用例 1: 2门课，[[1,0]] -> true（0->1，无环）
    int pre1[][2] = {{1, 0}};
    int* pPre1[1];
    pPre1[0] = pre1[0];
    int colSize1[] = {2};
    printf("Test 1: expected=true,  got=%s\n",
           canFinish(2, pPre1, 1, colSize1) ? "true" : "false");

    // 测试用例 2: 2门课，[[1,0],[0,1]] -> false（0->1->0，有环）
    int pre2[][2] = {{1, 0}, {0, 1}};
    int* pPre2[2];
    pPre2[0] = pre2[0]; pPre2[1] = pre2[1];
    int colSize2[] = {2, 2};
    printf("Test 2: expected=false, got=%s\n",
           canFinish(2, pPre2, 2, colSize2) ? "true" : "false");

    // 测试用例 3: 5门课，[[1,0],[2,1],[3,2],[4,3]] -> true（链状，无环）
    int pre3[][2] = {{1,0},{2,1},{3,2},{4,3}};
    int* pPre3[4];
    for (int i = 0; i < 4; i++) pPre3[i] = pre3[i];
    int colSize3[] = {2, 2, 2, 2};
    printf("Test 3: expected=true,  got=%s\n",
           canFinish(5, pPre3, 4, colSize3) ? "true" : "false");

    // 测试用例 4: 3门课，[[0,1],[0,2],[1,2]] -> true
    int pre4[][2] = {{0,1},{0,2},{1,2}};
    int* pPre4[3];
    for (int i = 0; i < 3; i++) pPre4[i] = pre4[i];
    int colSize4[] = {2, 2, 2};
    printf("Test 4: expected=true,  got=%s\n",
           canFinish(3, pPre4, 3, colSize4) ? "true" : "false");

    // 测试用例 5: 1门课，无先修 -> true
    printf("Test 5: expected=true,  got=%s\n",
           canFinish(1, NULL, 0, NULL) ? "true" : "false");

    return 0;
}
