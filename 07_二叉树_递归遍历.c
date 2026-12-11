#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char E;

typedef struct TreeNode {
    E element;
    struct TreeNode* left;
    struct TreeNode* right;
} * Node;

// 递归前序遍历：根 -> 左 -> 右
void preOrder(Node root) {
    if (root == NULL) return;
    printf("%c", root->element);
    preOrder(root->left);
    preOrder(root->right);
}

// 递归中序遍历：左 -> 根 -> 右
void inOrder(Node root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%c", root->element);
    inOrder(root->right);
}

// 递归后序遍历：左 -> 右 -> 根
void postOrder(Node root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%c", root->element);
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
    c->left = f;

    printf("前序: "); preOrder(a);  printf("\n");
    printf("中序: "); inOrder(a);   printf("\n");
    printf("后序: "); postOrder(a); printf("\n");
    return 0;
}
