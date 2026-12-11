#include <stdio.h>
#include <string.h>

// 最长不重复字符子串（滑动窗口，力扣 LeetCode 第 3 题）
// 题目：给定一个字符串，找出其中不含重复字符的最长子串的长度

int lengthOfLongestSubstring(char* s) {
    int pos[256];
    for (int i = 0; i < 256; i++) pos[i] = -1;

    int l = 0;          // 左指针
    int maxlen = 0;     // 记录最长长度
    int len = strlen(s);

    for (int r = 0; r < len; r++) {
        char c = s[r];
        if (pos[c] >= l) {        // 窗口内出现重复
            l = pos[c] + 1;       // 左指针右移，甩掉重复字符
        }
        pos[c] = r;               // 更新字符最新位置
        if (r - l + 1 > maxlen)   // 更新最大长度
            maxlen = r - l + 1;
    }
    return maxlen;
}

int main() {
    char s[100001];
    scanf("%s", s);
    printf("%d\n", lengthOfLongestSubstring(s));
    return 0;
}
