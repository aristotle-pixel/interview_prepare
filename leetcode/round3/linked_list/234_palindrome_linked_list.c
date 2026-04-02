#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// 题目: 234. Palindrome Linked List
// 思路: 三步法
//   1. 快慢指针找中点（慢指针停在前半末尾）
//   2. 翻转后半链表
//   3. 逐一比较前半与翻转后的后半，全部相等则为回文

typedef struct ListNode {
    int val;
    struct ListNode* next;
} ListNode;

// 翻转链表，返回新头节点
ListNode* reverseList(ListNode* head) {
    ListNode* prev = NULL;
    ListNode* curr = head;
    while (curr) {
        ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true;

    // 1. 快慢指针找前半末尾
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    // slow 现在指向前半的最后一个节点

    // 2. 翻转后半
    ListNode* secondHalf = reverseList(slow->next);

    // 3. 比较
    ListNode* p1 = head;
    ListNode* p2 = secondHalf;
    bool result = true;
    while (p2) {
        if (p1->val != p2->val) {
            result = false;
            break;
        }
        p1 = p1->next;
        p2 = p2->next;
    }

    // 可选：恢复链表（此处省略）
    return result;
}

// 辅助：创建链表节点
ListNode* newNode(int val) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

// 辅助：释放链表
void freeList(ListNode* head) {
    while (head) {
        ListNode* tmp = head;
        head = head->next;
        free(tmp);
    }
}

int main() {
    // 测试用例 1: 1->2->2->1 -> true
    ListNode* l1 = newNode(1);
    l1->next = newNode(2);
    l1->next->next = newNode(2);
    l1->next->next->next = newNode(1);
    printf("Test 1: expected=true,  got=%s\n",
           isPalindrome(l1) ? "true" : "false");
    freeList(l1);

    // 测试用例 2: 1->2 -> false
    ListNode* l2 = newNode(1);
    l2->next = newNode(2);
    printf("Test 2: expected=false, got=%s\n",
           isPalindrome(l2) ? "true" : "false");
    freeList(l2);

    // 测试用例 3: 1->2->1 -> true（奇数长度回文）
    ListNode* l3 = newNode(1);
    l3->next = newNode(2);
    l3->next->next = newNode(1);
    printf("Test 3: expected=true,  got=%s\n",
           isPalindrome(l3) ? "true" : "false");
    freeList(l3);

    // 测试用例 4: 1 -> true（单节点）
    ListNode* l4 = newNode(1);
    printf("Test 4: expected=true,  got=%s\n",
           isPalindrome(l4) ? "true" : "false");
    freeList(l4);

    // 测试用例 5: 1->2->3->2->1 -> true
    ListNode* l5 = newNode(1);
    l5->next = newNode(2);
    l5->next->next = newNode(3);
    l5->next->next->next = newNode(2);
    l5->next->next->next->next = newNode(1);
    printf("Test 5: expected=true,  got=%s\n",
           isPalindrome(l5) ? "true" : "false");
    freeList(l5);

    // 测试用例 6: 1->2->3->4->5 -> false
    ListNode* l6 = newNode(1);
    l6->next = newNode(2);
    l6->next->next = newNode(3);
    l6->next->next->next = newNode(4);
    l6->next->next->next->next = newNode(5);
    printf("Test 6: expected=false, got=%s\n",
           isPalindrome(l6) ? "true" : "false");
    freeList(l6);

    return 0;
}
