#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char E;

typedef struct TreeNode {
    E element;
    struct TreeNode* left;
    struct TreeNode* right;
} * Node;

typedef Node T;

struct QueueNode {
    T element;
    struct QueueNode * next;
};

typedef struct QueueNode * QNode;

struct Queue {
    QNode front, rear;
};

typedef struct Queue * LinkedQueue;

_Bool initQueue(LinkedQueue queue) {
    QNode node = malloc(sizeof(struct QueueNode));
    if (node == NULL) return 0;
    node -> next = NULL;
    queue -> front = queue -> rear = node;
    return 1;
}

_Bool offerQueue(LinkedQueue queue, T element) {
    QNode node = malloc(sizeof(struct QueueNode));
    if (node == NULL) return 0;
    node -> element = element;
    queue -> rear -> next = node;
    queue -> rear = node;
    return 1;
}

_Bool isEmpty(LinkedQueue queue) {
    return queue -> front == queue -> rear;
}

T pollQueue(LinkedQueue queue) {
    T e = queue -> front -> next -> element;
    QNode node = queue -> front -> next;
    queue -> front -> next = queue -> front -> next -> next;
    if (queue -> rear == node) queue -> rear = queue -> front;
    free(node);
    return e;
}

// 层序遍历：借助队列，一层一层从左到右访问
void levelOrder(Node root) {
    if (root == NULL) return;
    struct Queue queue;
    initQueue(&queue);
    offerQueue(&queue, root);
    while (!isEmpty(&queue)) {
        Node node = pollQueue(&queue);
        printf("%c ", node->element);
        if (node->left)  offerQueue(&queue, node->left);
        if (node->right) offerQueue(&queue, node->right);
    }
    free(queue.front);
}

int main() {
    Node a = (Node)malloc(sizeof(struct TreeNode));
    Node b = (Node)malloc(sizeof(struct TreeNode));
    Node c = (Node)malloc(sizeof(struct TreeNode));
    Node d = (Node)malloc(sizeof(struct TreeNode));
    Node e = (Node)malloc(sizeof(struct TreeNode));
    Node f = (Node)malloc(sizeof(struct TreeNode));
    a->element = 'A';
    b->element = 'B';
    c->element = 'C';
    d->element = 'D';
    e->element = 'E';
    f->element = 'F';

    a->left = b;
    b->left = d;
    a->right = c;
    b->right = e;
    c->left = c->right = d->left = d->right = e->left = e->right = f->left = f->right = NULL;
    c->right = f;

    printf("层序: ");
    levelOrder(a);
    printf("\n");
    return 0;
}
