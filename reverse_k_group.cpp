#include <iostream>

struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

ListNode *reverse(ListNode *head, ListNode *tail)
{
    ListNode *cur = head;
    ListNode *pre = NULL;

    while (cur != tail) {
        struct ListNode *next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    return pre;
}

ListNode *reverseKGroup(ListNode *head, int k)
{
    ListNode dummy(0);
    dummy.next = head;
    ListNode *pre = &dummy;

    while (head) {
        ListNode *tail = pre;
        for (int i = 0; i < k; i++) {
            tail = tail->next;
            if (!tail) return dummy.next;
        }
        ListNode *next = tail->next;
        ListNode *newHead = reverse(head, next);

        pre->next = newHead;
        pre = head;
        head = next;
    }
    return dummy.next;
}
