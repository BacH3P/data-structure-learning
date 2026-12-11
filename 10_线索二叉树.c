#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char E;

typedef struct TreeNode {
    E element;
    struct TreeNode* left;
    struct TreeNode* right;
    int leftTag, rightTag;   // 1 表示是线索（指向前驱/后继），0 表示是真实孩子
} * Node;

Node createNode(E element) {
    Node node = malloc(sizeof(struct TreeNode));
    node -> left = node -> right = NULL;
    node -> leftTag = node -> rightTag = 0;
    node -> element = element;
    return node;
}

Node pre = NULL;   // 全局变量，记录上一次访问的节点

// 中序线索化
void inOrderThreaded(Node root) {
    if (root == NULL) return;
    if (root -> leftTag == 0)
        inOrderThreaded(root -> left);

    if (root -> left == NULL) {
        root -> left = pre;
        root -> leftTag = 1;
    }
    if (pre && pre -> right == NULL) {
        pre -> right = root;
        pre -> rightTag = 1;
    }
    pre = root;

    if (root -> rightTag == 0)
        inOrderThreaded(root -> right);
}

// 利用线索的中序遍历（不用递归、不用栈）
void inOrder(Node root) {
    while (root) {
        while (root && root -> leftTag == 0)
            root = root -> left;

        printf("%c", root -> element);

        while (root && root -> rightTag == 1) {
            root = root -> right;
            printf("%c", root -> element);
        }
        root = root -> right;
    }
}

int main() {
    Node a = createNode('A');
    Node b = createNode('B');
    Node c = createNode('C');
    Node d = createNode('D');
    Node e = createNode('E');

    a -> left = b;
    b -> left = d;
    a -> right = c;
    b -> right = e;
    inOrderThreaded(a);
    inOrder(a);
    return 0;
}
