#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node *prev, *next;
};

struct Node *head = NULL;  // dummy头
struct Node *tail = NULL;  // dummy尾

void init() {
    head = malloc(sizeof(struct Node));
    tail = malloc(sizeof(struct Node));
    head->prev = NULL;
    head->next = tail;
    tail->prev = head;
    tail->next = NULL;
}

// 你来实现以下函数：

void insert_front(int val)       // 头部插入
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->val = val;

    node->prev = head;
    node->next = head->next;

    head->next->prev = node;
    head->next = node;
}
void insert_back(int val)        // 尾部插入
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->val = val;

    node->next = tail;
    node->prev = tail->prev;

    tail->prev->next = node;
    tail->prev = node;
}
void delete_front()              // 删除头部
{
    if (head->next == tail) return;
    struct Node *node = head->next;
    head->next->next->prev = head;
    head->next = head->next->next;
    free(node);
}
void delete_back()               // 删除尾部
{
    if (tail->prev == head) return;
    struct Node *node = tail->prev;
    tail->prev->prev->next = tail;
    tail->prev = tail->prev->prev;
    free(node);
}
void delete_by_val(int val)       // 按值删除第一个匹配节点
{
    struct Node *node = head;
    while (node != tail) {
        if (node->val == val) {
            break;
        }
        node = node->next;
    }
    if (node == tail) return;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
}
void print_list()                 // 正向打印
{
    struct Node *node = head->next;
    while (node != tail) {
        printf("%d ", node->val);
        node = node->next;
    }
    printf("\n");
}
void print_list_reverse()         // 反向打印
{
    struct Node *node = tail->prev;
    while (node != head) {
        printf("%d ", node->val);
        node = node->prev;
    }
    printf("\n");
}

int main() {
    init();
    insert_front(1);
    insert_front(2);
    insert_back(3);
    print_list();         // 2 1 3
    print_list_reverse(); // 3 1 2
    delete_front();
    delete_back();
    print_list();         // 1
    insert_back(4);
    insert_back(5);
    delete_by_val(4);
    print_list();         // 1 5
    return 0;
}
