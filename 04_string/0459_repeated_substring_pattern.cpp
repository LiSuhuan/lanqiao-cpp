// LeetCode 459. 重复的子字符串
// 题目：https://leetcode.cn/problems/repeated-substring-pattern/
// 输入：一个字符串 s
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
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
    cout << (Solution().repeatedSubstringPattern(s) ? "true" : "false") << "\n";
    return 0;
}
