// LeetCode 844. 比较含退格的字符串（27 相关题目推荐）
// 题目：https://leetcode.cn/problems/backspace-string-compare/
// 输入：两个字符串 s t（# 表示退格）
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool backspaceCompare(string s, string t) {
        // TODO
        (void)s;
        (void)t;
        return false;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s >> t)) return 0;
    cout << (Solution().backspaceCompare(s, t) ? "true" : "false") << "\n";
    return 0;
}
