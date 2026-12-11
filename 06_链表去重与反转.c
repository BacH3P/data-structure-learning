#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

// 删除排序链表中重复的元素（保留一个）
struct ListNode * deleteDuplicates(struct ListNode * head) {
    struct ListNode * node = head;
    while (node != NULL && node->next != NULL) {
        if (node->val == node->next->val) {
            node->next = node->next->next;
        } else {
            node = node->next;
        }
    }
    return head;
}

// 反转链表
struct ListNode * reverseList(struct ListNode * head) {
    struct ListNode * newHead = NULL, * tmp;
    while (head) {
        tmp = head->next;
        head->next = newHead;
        newHead = head;
        head = tmp;
    }
    return newHead;
}
