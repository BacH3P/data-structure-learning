#include <stdio.h>

// 出现次数最多的前 N 个数（手写哈希表，不用 STL）
// 题目：给定一个数组，输出出现次数最多的前 N 个数

#define HASH_SIZE 10007

typedef struct Node {
    int key;            // 数字
    int count;          // 出现次数
    struct Node* next;  // 链表法解决哈希冲突
} Node;

Node* hashTable[HASH_SIZE];

// 哈希函数
int hash(int key) {
    return (key % HASH_SIZE + HASH_SIZE) % HASH_SIZE;
}

// 找到返回节点，找不到新建
Node* findOrCreate(int key) {
    int h = hash(key);
    Node* p = hashTable[h];
    while (p) {
        if (p->key == key) return p;
        p = p->next;
    }
    Node* n = (Node*)malloc(sizeof(Node));
    n->key = key;
    n->count = 0;
    n->next = hashTable[h];
    hashTable[h] = n;
    return n;
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        findOrCreate(x)->count++;
    }

    // 把所有 (key,count) 收集到数组
    int total = 0;
    Node* list[100000];
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* p = hashTable[i];
        while (p) {
            list[total++] = p;
            p = p->next;
        }
    }

    // 手写冒泡排序：按次数降序
    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - 1 - i; j++)
            if (list[j]->count < list[j + 1]->count) {
                Node* t = list[j];
                list[j] = list[j + 1];
                list[j + 1] = t;
            }

    // 输出前 k 个
    for (int i = 0; i < k && i < total; i++)
        printf("%d ", list[i]->key);
    return 0;
}
