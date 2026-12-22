// LeetCode 20. 有效的括号
// 题目：https://leetcode.cn/problems/valid-parentheses/
// 输入：一个括号字符串 s
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        // TODO
        (void)s;
        return false;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    cout << (Solution().isValid(s) ? "true" : "false") << "\n";
    return 0;
}
