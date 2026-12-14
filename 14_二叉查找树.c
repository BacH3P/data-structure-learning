#include <stdio.h>
#include <stdlib.h> // 必须加上这个，否则 malloc 会报错

typedef int E;

typedef struct TreeNode {
    E element;
    struct TreeNode * left;
    struct TreeNode * right;
} * Node;

Node createNode(E element) {
    Node node = malloc(sizeof(struct TreeNode));
    node->left = node->right = NULL;
    node->element = element;
    return node;
}

Node insert(Node root, E element) {
    if (root) {
        if (root->element > element) // 插入值小于当前结点，放到左边
            root->left = insert(root->left, element);
        else if (root->element < element) // 插入值大于当前结点，放到右边
            root->right = insert(root->right, element);
    } else { // 结点为空，找到插入位置，创建结点
        root = createNode(element);
    }
    return root;
}

Node find(Node root, E target) {
    while (root) {
        if (root->element > target)
            root = root->left;
        else if (root->element < target)
            root = root->right;
        else
            return root;
    }
    return NULL;
}

Node findMax(Node root) {
    while (root && root->right)
        root = root->right;
    return root;
}

void inOrder(Node root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->element);
    inOrder(root->right);
}

Node delete(Node root, E target) {
    if (root == NULL) return NULL;

    if (target < root->element) {
        root->left = delete(root->left, target);
    } else if (target > root->element) {
        root->right = delete(root->right, target);
    } else {
        // 找到了要删除的结点
        if (root->left && root->right) {
            // 左右都有孩子：找左子树最大值替换，再删掉那个最大值
            Node max = findMax(root->left);
            E maxVal = max->element;      // 先记住最大值
            root->element = maxVal;       // 用最大值替换当前结点
            root->left = delete(root->left, maxVal); // 去左子树删掉那个最大值（用原来的值删，不能用被改过的 root->element）
        } else {
            // 只有一个孩子或没有孩子：直接让子结点顶上来
            Node tmp = root;
            if (root->right) {
                root = root->right;
            } else {
                root = root->left;
            }
            free(tmp);
        }
    }
    return root;
}

int main() {
    Node root = insert(NULL, 18); // 插入后，得到根结点
    insert(root, 10);
    insert(root, 20);
    insert(root, 7);
    insert(root, 15);
    insert(root, 22);
    insert(root, 9);

    printf("删除前中序遍历: ");
    inOrder(root);
    printf("\n");

    root = delete(root, 10); // 注意：delete 可能改根结点，要接住返回值
    printf("删除10后中序遍历: ");
    inOrder(root);
    printf("\n");

    return 0;
}
