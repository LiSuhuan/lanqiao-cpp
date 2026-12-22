// LeetCode 541. 反转字符串 II
// 题目：https://leetcode.cn/problems/reverse-string-ii/
// 输入：第一行 s，第二行 k
// 输出：处理后的字符串
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reverseStr(string s, int k) {
        // TODO
        (void)s;
        (void)k;
        return "";
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;
    if (!(cin >> s >> k)) return 0;
    cout << Solution().reverseStr(s, k) << "\n";
    return 0;
}
