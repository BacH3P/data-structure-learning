#include <stdio.h>
#include <stdlib.h>

typedef int E;

struct ListNode {
    E element;
    struct ListNode * next;
    struct ListNode * prev;
};

typedef struct ListNode * Node;

void initNode(Node head) {
    head -> next = NULL;
    head -> prev = NULL;
}

_Bool insertList(Node head, E element, int index) {
    if (index < 1) return 0;
    while (--index) {
        head = head -> next;
        if (head == NULL) return 0;
    }
    Node node = malloc(sizeof(struct ListNode));
    if (node == NULL) return 0;
    node -> element = element;
    if (head -> next) {
        node -> next = head -> next;
        head -> next -> prev = node;
    } else {
        node -> next = NULL;
    }
    head -> next = node;
    node -> prev = head;
    return 1;
}

_Bool deleteList(Node head, int index) {
    if (index < 1) return 0;
    while (--index) {
        head = head -> next;
        if (head == NULL) return 0;
    }
    if (head -> next == NULL) return 0;
    Node tmp = head -> next;
    if (head -> next -> next) {
        head -> next -> next -> prev = head;
        head -> next = head -> next -> next;
    } else {
        head -> next = NULL;
    }
    free(tmp);
    return 1;
}

int main() {
    struct ListNode head;
    initNode(&head);
    return 0;
}
