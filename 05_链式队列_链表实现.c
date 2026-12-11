#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int E;

struct LNnode {
    E element;
    struct LNnode * next;
};

typedef struct LNnode * Node;

struct Queue {
    Node front, rear;
};

typedef struct Queue * LinkQueue;

bool initQueue(LinkQueue queue) {
    Node node = malloc(sizeof(struct LNnode));
    if (node == NULL) return false;
    node -> next = NULL;
    queue -> rear = queue -> front = node;
    return true;
}

void printQueue(LinkQueue queue) {
    printf("<<< ");
    Node node = queue -> front -> next;
    while (node) {
        printf("%d ", node -> element);
        node = node -> next;
    }
    printf("<<<\n");
}

bool offerQueue(LinkQueue queue, E element) {
    Node node = malloc(sizeof(struct LNnode));
    if (node == NULL) return false;
    node -> next = NULL;
    node -> element = element;
    queue -> rear -> next = node;
    queue -> rear = node;
    return true;
}

bool isEmpty(LinkQueue queue) {
    return queue -> rear == queue -> front;
}

E pollQueue(LinkQueue queue) {
    Node tmp = queue -> front -> next;
    E e = tmp -> element;
    queue -> front -> next = queue -> front -> next -> next;
    if (queue -> rear == tmp) queue -> rear = queue -> front;
    free(tmp);
    return e;
}

int main() {
    struct Queue queue;
    initQueue(&queue);
    for (int i = 0; i < 5; ++i) {
        offerQueue(&queue, i * 100);
    }
    printQueue(&queue);
    return 0;
}
