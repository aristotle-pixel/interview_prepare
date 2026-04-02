#include <stdio.h>
#include <stdlib.h>

// 双向链表节点
struct Node {
    int key, val;
    struct Node *prev, *next;
};

// LRU Cache
struct LRUCache {
    int capacity;
    int size;
    struct Node *head, *tail;  // dummy头尾节点
    struct Node *map[1000];    // 哈希表（数组模拟，key作为下标）
};

struct LRUCache *cache;

// 初始化
void lru_init(int capacity) {
    cache = (struct LRUCache *)malloc(sizeof(struct LRUCache));
    cache->capacity = capacity;
    cache->size = 0;
    cache->head = (struct Node *)malloc(sizeof(struct Node));
    cache->tail = (struct Node *)malloc(sizeof(struct Node));
    cache->head->prev = NULL;
    cache->head->next = cache->tail;
    cache->tail->prev = cache->head;
    cache->tail->next = NULL;
    for (int i = 0; i < 1000; i++) cache->map[i] = NULL;
}

// 把节点移到链表头部（最近使用）
void move_to_front(struct Node *node) {
    // 先从当前位置摘除
    if (node->prev != NULL) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    // 插到head后面
    node->next = cache->head->next;
    node->prev = cache->head;
    cache->head->next->prev = node;
    cache->head->next = node;
}

int lru_get(int key) {
    struct Node *node = cache->map[key];
    if (!node) return -1;
    move_to_front(node);
    return node->val;
}

void lru_put(int key, int val) {
    struct Node *node = cache->map[key];
    if (node) {
        node->val = val;
        move_to_front(node);
        return;
    }
    node = (struct Node *)malloc(sizeof(struct Node));
    node->prev = NULL;
    node->next = NULL;
    node->val = val;
    node->key = key;
    cache->map[key] = node;
    move_to_front(node);
    cache->size++;
    if (cache->size > cache->capacity) {
        struct Node *lru = cache->tail->prev;
        lru->prev->next = cache->tail;
        cache->tail->prev = lru->prev;
        cache->map[lru->key] = NULL;
        free(lru);
        cache->size--;
    }
}

int main() {
    lru_init(3);
    lru_put(1, 10);
    lru_put(2, 20);
    lru_put(3, 30);
    printf("get(1) = %d\n", lru_get(1));  // 10
    lru_put(4, 40);                        // 淘汰最久未使用的(2)
    printf("get(2) = %d\n", lru_get(2));  // -1
    printf("get(3) = %d\n", lru_get(3));  // 30
    printf("get(4) = %d\n", lru_get(4));  // 40
    return 0;
}
