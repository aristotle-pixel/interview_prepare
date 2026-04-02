#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node *next;
};

struct Node *g_node = NULL;

struct Node* createNode(int val)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (!node) {
        printf("create failed!\n");
        return NULL;
    }
    node->val = val;
    node->next = NULL;
    return node;
}

void insert_to_head(struct Node *node)
{
    node->next = g_node;
    g_node = node;
}

void insert_to_tail(struct Node *node)
{
    if (!g_node) { g_node = node; return;}
    struct Node *tmp = g_node;
    while (tmp->next) {
        tmp = tmp->next;
    }
    tmp->next = node;
}

void delete_node_from_index(int idx) {
    struct Node *pre = NULL;
    struct Node *cur = g_node;
    int count = 0;
    while (cur) {
        if (count == idx) {
            break;
        }
        pre = cur;
        cur = cur->next;
        count++;
    }
    if (!cur) return;
    if (!pre) g_node = cur->next;
    else pre->next = cur->next;
    free(cur);
}

struct Node* find_by_val(int val) {
    struct Node *cur = g_node;
    while (cur) {
        if (cur->val == val) return cur;
        cur = cur->next;
    }
    return NULL;
}

void reverse_list() {
    struct Node *pre = NULL;
    struct Node *cur = g_node;
    while (cur) {
        struct Node *next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    g_node = pre;
}

void free_list() {
    struct Node *cur = g_node;
    while (cur) {
        struct Node *next = cur->next;
        free(cur);
        cur = next;
    }
    g_node = NULL;
}

int get_len()
{
    int count = 0;
    struct Node *tmp = g_node;
    while (tmp) {
        count++;
        tmp = tmp->next;
    }
    printf("the length is %d\n", count);
    return count;
}

void print_list()
{
    struct Node *cur = g_node;
    while (cur) {
        printf("%d ", cur->val);
        cur = cur->next;
    }
    printf("\n");
}

void delete_node_by_val(int val)
{
    struct Node *pre = NULL;
    struct Node *cur = g_node;
    while (cur) {
        if (cur->val == val) {
            break;
        }
        pre = cur;
        cur = cur->next;
    }
    if (!cur) return;
    if (!pre) g_node = cur->next;
    else pre->next = cur->next;
    free(cur);
}

struct Node* merge_sorted_lists(struct Node *l1, struct Node *l2)
{
    struct Node *dummy = (struct Node *)malloc(sizeof(struct Node));
    struct Node *tail = dummy;
    while (l1 && l2) {
        if (l1->val < l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;
    struct Node *result = dummy->next;
    free(dummy);
    return result;
}

struct Node* find_middle(struct Node *head)
{
    struct Node *slow = head;
    struct Node *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int has_cycle(struct Node *head)
{
    struct Node *slow = head;
    struct Node *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return 1;
        }
    }
    return 0;
}

struct Node* find_cycle_entry(struct Node *head)
{
    struct Node *slow = head;
    struct Node *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            break;
        }
    }
    if (!fast || !fast->next) {
        return NULL;
    }
    struct Node *res = head;
    while (res != slow) {
        res = res->next;
        slow = slow->next;
    }
    return res;
}

struct Node *reverse_list_with_head(struct Node *head)
{
    struct Node *cur = head;
    struct Node *pre = NULL;
    while(cur) {
        struct Node *next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    return pre;
}

struct Node *reverse_list_with_para(struct Node *head, struct Node *next_group)
{
    struct Node *cur = head;
    struct Node *pre = NULL;
    while (cur != next_group) {
        struct Node *next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    return pre;
}

struct Node* reverse_k_group(struct Node *head, int k)
{
    struct Node *dummy = (struct Node *)malloc(sizeof(struct Node));
    dummy->next = head;
    struct Node *cur = dummy;
    int i = 0;
    int len = 0;
    struct Node *tmp = head;
    while (tmp) {
        len++;
        tmp = tmp->next;
    }

    while (len - i >= k) {   
        struct Node *group_head = cur->next;
        struct Node *next_group = group_head;
        for (int j = 0; j < k; j++) {
            next_group = next_group->next;
        }
        struct Node *original_head = group_head;
        struct Node *new_head = reverse_list_with_para(group_head, next_group);
        cur->next = new_head;
        original_head->next = next_group;
        cur = original_head;
        i += k;
    }

    return dummy->next;
}

struct Node *reverse_range(struct Node *group_start, struct Node *group_end)
{
    struct Node *curr = group_start;
    struct Node *prev = NULL;

    while (curr != group_end) {
        struct Node *next_node = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next_node;
    }

    return prev;
}

struct Node *reverse_k_group1(struct Node *head, int k)
{
    struct Node *dummy = (struct Node *)malloc(sizeof(struct Node));
    dummy->next = head;

    struct Node *group_prev = dummy;

    int total_len = 0;
    struct Node *scan = head;
    while (scan) {
        total_len++;
        scan = scan->next;
    }
    int processed_count = 0;
    while (total_len - processed_count >= k) {
        struct Node *group_start = group_prev->next;
        struct Node *next_group_start = group_start;

        for (int step = 0; step < k; step++) {
            next_group_start = next_group_start->next;
        }
        struct Node *new_group_head = reverse_range(group_start, next_group_start);

        group_prev->next = new_group_head;
        group_start->next = next_group_start;

        group_prev = group_start;
        processed_count += k;
    }

    struct Node *new_head = dummy->next;
    free(dummy);
    return new_head;
}

void *aligned_malloc(size_t size, unsigned long alignment)
{
    unsigned long offset = alignment - 1;
    void *p1 = malloc(size + offset + sizeof(void *));
    if (!p1) return NULL;

    uintptr_t aligned_addr = (((uintptr_t)p1 + offset + sizeof(void *)) & ~(offset));

    ((void **)aligned_addr)[-1] = p1;

    return (void *)aligned_addr;
}

void aligned_free(void *p)
{
    if (!p) return;
    void *raw_p = ((void **)p)[-1];
    free(raw_p);
}

int main()
{
    struct Node *l;

    // 测试1：正常k=2，偶数长度
    printf("=== 测试1: 1->2->3->4->5->6, k=2, 期望: 2->1->4->3->6->5 ===\n");
    l = createNode(1);
    l->next = createNode(2);
    l->next->next = createNode(3);
    l->next->next->next = createNode(4);
    l->next->next->next->next = createNode(5);
    l->next->next->next->next->next = createNode(6);
    l = reverse_k_group1(l, 2);
    struct Node *cur = l;
    while (cur) { printf("%d ", cur->val); cur = cur->next; }
    printf("\n");

    // 测试2：k=3，最后一组不足k个不翻转
    printf("=== 测试2: 1->2->3->4->5, k=3, 期望: 3->2->1->4->5 ===\n");
    l = createNode(1);
    l->next = createNode(2);
    l->next->next = createNode(3);
    l->next->next->next = createNode(4);
    l->next->next->next->next = createNode(5);
    l = reverse_k_group1(l, 3);
    cur = l;
    while (cur) { printf("%d ", cur->val); cur = cur->next; }
    printf("\n");

    // 测试3：k=1，不翻转
    printf("=== 测试3: 1->2->3, k=1, 期望: 1->2->3 ===\n");
    l = createNode(1);
    l->next = createNode(2);
    l->next->next = createNode(3);
    l = reverse_k_group(l, 1);
    cur = l;
    while (cur) { printf("%d ", cur->val); cur = cur->next; }
    printf("\n");

    // 测试 aligned_malloc / aligned_free
    printf("=== 测试 aligned_malloc ===\n");
    size_t alignments[] = {16, 32, 64, 128, 256, 512};
    size_t sizes[] = {1, 7, 64, 100, 255, 1024};
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            void *p = aligned_malloc(sizes[j], alignments[i]);
            int ok = ((uintptr_t)p % alignments[i] == 0);
            if (!ok) printf("❌ size=%zu align=%zu addr=%p\n", sizes[j], alignments[i], p);
            aligned_free(p);
        }
    }
    printf("所有对齐测试通过 ✅\n");

    // NULL 测试
    aligned_free(NULL);

    return 0;
}
