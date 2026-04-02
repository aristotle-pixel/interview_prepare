#include <stdio.h>
#include <stdlib.h>

// 用双链表实现双端队列（deque）
// 支持从两端插入和删除

struct Node {
    int val;
    struct Node *prev, *next;
};

struct Deque {
    struct Node *head, *tail;  // dummy头尾
    int size;
};

struct Deque *dq;

void deque_init()
{
    dq = (struct Deque *)malloc(sizeof(struct Deque));
    dq->head = (struct Node *)malloc(sizeof(struct Node));
    dq->tail = (struct Node *)malloc(sizeof(struct Node));
    dq->head->val = 0;
    dq->tail->val = 0;
    dq->head->next = dq->tail;
    dq->head->prev = NULL;
    dq->tail->prev = dq->head;
    dq->tail->next = NULL;
    dq->size = 0;
}
void push_front(int val)   // 从头部入队
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->val = val;
    node->prev = dq->head;
    node->next = dq->head->next;
    dq->head->next->prev = node;
    dq->head->next = node;
    dq->size++;
}
void push_back(int val)    // 从尾部入队
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->val = val;
    node->prev = dq->tail->prev;
    node->next = dq->tail;
    dq->tail->prev->next = node;
    dq->tail->prev = node;
    dq->size++;
}
int pop_front()            // 从头部出队
{
    if (dq->size == 0) {
        return 0;
    }
    struct Node *del_node = dq->head->next;
    int val = del_node->val;
    dq->head->next = dq->head->next->next;
    dq->head->next->prev = dq->head;
    free(del_node);
    dq->size--;
    return val;
}
int pop_back()             // 从尾部出队
{
    if (dq->size == 0) {
        return 0;
    }
    struct Node *del_node = dq->tail->prev;
    int val = del_node->val;
    dq->tail->prev = dq->tail->prev->prev;
    dq->tail->prev->next = dq->tail;
    free(del_node);
    dq->size--;
    return val;
}
int peek_front()           // 查看头部
{
    if (dq->size == 0) {
        return 0;
    } else {
        return dq->head->next->val;
    }
}
int peek_back()            // 查看尾部
{
    if (dq->size == 0) {
        return 0;
    } else {
        return dq->tail->prev->val;
    }
}
int is_empty()             // 是否为空
{
    if (dq->size == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    deque_init();
    push_back(1);
    push_back(2);
    push_front(0);
    printf("front: %d\n", peek_front());  // 0
    printf("back: %d\n", peek_back());    // 2
    printf("pop_front: %d\n", pop_front()); // 0
    printf("pop_back: %d\n", pop_back());   // 2
    printf("front: %d\n", peek_front());  // 1
    return 0;
}
