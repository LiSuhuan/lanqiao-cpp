// LeetCode 28. 找出字符串中第一个匹配项的下标（KMP）
// 题目：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
// 输入：两个字符串 haystack needle
// 输出：首次匹配的下标，不存在输出 -1
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int strStr(string haystack, string needle) {
        // TODO
        (void)haystack;
        (void)needle;
        return -1;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string haystack, needle;
    if (!(cin >> haystack >> needle)) return 0;
    cout << Solution().strStr(haystack, needle) << "\n";
    return 0;
}
