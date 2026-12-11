#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char E;

typedef struct TreeNode {
    E element;
    struct TreeNode* left;
    struct TreeNode* right;
    int flag;   // 后序遍历用：0=还没访问右子树，1=已访问右子树
} * Node;

typedef struct StackNode {
    Node element;
    struct StackNode* next;
} * Stack;

void initStack(Stack head) {
    head -> next = NULL;
}

_Bool isEmpty(Stack head) {
    return head -> next == NULL;
}

void pushStack(Stack head, Node element) {
    Stack node = (Stack)malloc(sizeof(struct StackNode));
    node -> element = element;
    node -> next = head -> next;
    head -> next = node;
}

Node popStack(Stack head) {
    if (head -> next == NULL) return NULL;
    Stack top = head -> next;
    head -> next = top -> next;
    Node e = top -> element;
    free(top);
    return e;
}

Node peekStack(Stack head) {
    return head -> next -> element;
}

// 迭代前序：根 -> 左 -> 右
void preOrderCycle(Node root) {
    struct StackNode head;
    initStack(&head);
    while (root || !isEmpty(&head)) {
        while (root) {
            printf("%c", root->element);
            pushStack(&head, root);
            root = root->left;
        }
        Node node = popStack(&head);
        root = node->right;
    }
}

// 迭代中序：左 -> 根 -> 右
void inOrderCycle(Node root) {
    struct StackNode node;
    initStack(&node);
    while (root != NULL || !isEmpty(&node)) {
        while (root != NULL) {
            pushStack(&node, root);
            root = root->left;
        }
        root = popStack(&node);
        printf("%c", root->element);
        root = root->right;
    }
}

// 迭代后序：左 -> 右 -> 根（借助 flag 标记）
void postOrderCycle(Node root) {
    struct StackNode stack;
    initStack(&stack);
    while (root || !isEmpty(&stack)) {
        while (root) {
            pushStack(&stack, root);
            root->flag = 0;
            root = root->left;
        }
        root = peekStack(&stack);
        if (root->flag == 0) {
            root->flag = 1;
            root = root->right;
        } else {
            printf("%c", root->element);
            popStack(&stack);
            root = NULL;
        }
    }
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

    printf("迭代前序: "); preOrderCycle(a);  printf("\n");
    printf("迭代中序: "); inOrderCycle(a);   printf("\n");
    printf("迭代后序: "); postOrderCycle(a); printf("\n");
    return 0;
}
